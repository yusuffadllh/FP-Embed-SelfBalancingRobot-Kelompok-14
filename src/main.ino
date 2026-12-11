#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <Update.h>

#define PIN_L_IA 25
#define PIN_L_IB 26
#define PIN_R_IA 32
#define PIN_R_IB 33
#define PIN_SDA  22
#define PIN_SCL  21
#define PIN_LED  2

#define MOTOR_L_INV false
#define MOTOR_R_INV true
#define ANGLE_SIGN  1.0f
#define MPU_AXLE_Y  1

const char* AP_SSID = "Optimus Bot";
const char* AP_PASS = "12345678";

#define PWM_FREQ        5000
#define PWM_RES         8
#define LOOP_MS         5
#define FILTER_ALPHA    0.99f
#define FALL_ANGLE      30.0f
#define ARM_ANGLE       7.0f
#define ARM_TIME        0.3f
#define REMOTE_TIMEOUT  400
#define LEAN_SLEW       15.0f
#define I_LIMIT_PWM     60.0f

volatile float kp     = 20.0f;
volatile float ki     = 2.0f;
volatile float kd     = 1.0f;
volatile float trim   = 0.0f;
volatile float minpwm = 40.0f;
volatile float maxpwm = 190.0f;
volatile float lean   = 3.0f;
volatile float turng  = 50.0f;

struct Param { const char* key; volatile float* ref; };
Param plist[] = {
  {"kp", &kp}, {"ki", &ki}, {"kd", &kd}, {"trim", &trim},
  {"minpwm", &minpwm}, {"maxpwm", &maxpwm}, {"lean", &lean}, {"turn", &turng}
};
const int NPARAM = sizeof(plist) / sizeof(plist[0]);

volatile float angleFil = 0, angleRaw = 0, outDbg = 0;
volatile bool  armed = false;
volatile float remX = 0, remY = 0;
volatile uint32_t lastCmd = 0;
volatile uint32_t imuErr = 0;
volatile bool otaBusy = false;
volatile bool invL = MOTOR_L_INV, invR = MOTOR_R_INV;

int16_t logA[512], logU[512]; uint8_t logS[512];
volatile uint32_t logN = 0;
volatile float testL = 0, testR = 0;
volatile uint32_t lastTest = 0;
#define TEST_TIMEOUT 400

float gxOff = 0, gyOff = 0;
int16_t ax, ay, az, gx, gy, gz;

Preferences prefs;
WebServer server(80);

const int PWM_PINS[4] = {PIN_L_IA, PIN_L_IB, PIN_R_IA, PIN_R_IB};

void pwmInit() {
  for (int i = 0; i < 4; i++) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(PWM_PINS[i], PWM_FREQ, PWM_RES);
    ledcWrite(PWM_PINS[i], 0);
#else
    ledcSetup(i, PWM_FREQ, PWM_RES);
    ledcAttachPin(PWM_PINS[i], i);
    ledcWrite(i, 0);
#endif
  }
}

inline void pwmWrite(int idx, int duty) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PWM_PINS[idx], duty);
#else
  ledcWrite(idx, duty);
#endif
}

void setMotor(int idxIA, float v, bool inv) {
  if (inv) v = -v;
  int d = (int)fabsf(v);
  if (d > 255) d = 255;
  if (v > 0)      { pwmWrite(idxIA, d); pwmWrite(idxIA + 1, 0); }
  else if (v < 0) { pwmWrite(idxIA, 0); pwmWrite(idxIA + 1, d); }
  else            { pwmWrite(idxIA, 0); pwmWrite(idxIA + 1, 0); }
}

void motorsStop() { setMotor(0, 0, false); setMotor(2, 0, false); }

float applyDeadzone(float u) {
  float mx = maxpwm, mn = minpwm;
  if (u > mx) u = mx;
  if (u < -mx) u = -mx;
  float a = fabsf(u);
  if (a < 1.0f) return 0;

  const float ramp = 15.0f;
  float full = mn + ramp * (mx - mn) / mx;
  float out = (a < ramp) ? (a / ramp) * full : mn + a * (mx - mn) / mx;
  return (u > 0) ? out : -out;
}

volatile uint8_t MPU_ADDR = 0x68;
volatile bool imuOk = false;

void mpuWrite(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

bool mpuInit() {
  bool found = false;
  const uint8_t addrs[2] = {0x68, 0x69};
  for (int i = 0; i < 2 && !found; i++) {
    MPU_ADDR = addrs[i];
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x75);
    if (Wire.endTransmission(false) != 0) continue;
    Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)1);
    if (!Wire.available()) continue;
    uint8_t who = Wire.read();
    Serial.printf("MPU di alamat 0x%02X, WHO_AM_I = 0x%02X\n", MPU_ADDR, who);
    found = true;
  }
  if (!found) return false;

  mpuWrite(0x6B, 0x01);
  delay(100);
  mpuWrite(0x1A, 0x03);
  mpuWrite(0x1B, 0x08);
  mpuWrite(0x1C, 0x00);
  mpuWrite(0x19, 0x00);
  return true;
}

bool mpuRead() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)14) != 14) return false;
  ax = (Wire.read() << 8) | Wire.read();
  ay = (Wire.read() << 8) | Wire.read();
  az = (Wire.read() << 8) | Wire.read();
  Wire.read(); Wire.read();
  gx = (Wire.read() << 8) | Wire.read();
  gy = (Wire.read() << 8) | Wire.read();
  gz = (Wire.read() << 8) | Wire.read();
  return true;
}

float accelAngle() {
#if MPU_AXLE_Y
  float a = atan2f(-(float)ax, (float)az);
#else
  float a = atan2f((float)ay, (float)az);
#endif
  return a * 57.29578f * ANGLE_SIGN;
}

float gyroRate() {
#if MPU_AXLE_Y
  float r = ((float)gy - gyOff) / 65.5f;
#else
  float r = ((float)gx - gxOff) / 65.5f;
#endif
  return r * ANGLE_SIGN;
}

void calibrateGyro() {
  Serial.println("Kalibrasi gyro... JANGAN GERAKKAN ROBOT");
  for (int attempt = 0; attempt < 5; attempt++) {
    long sx = 0, sy = 0; int n = 0;
    int16_t minx = 32767, maxx = -32768, miny = 32767, maxy = -32768;
    for (int i = 0; i < 500; i++) {
      if (mpuRead()) {
        sx += gx; sy += gy; n++;
        if (gx < minx) minx = gx;
        if (gx > maxx) maxx = gx;
        if (gy < miny) miny = gy;
        if (gy > maxy) maxy = gy;
      }
      digitalWrite(PIN_LED, (i / 25) % 2);
      delay(3);
    }
    if (n > 0) { gxOff = sx / (float)n; gyOff = sy / (float)n; }
    if (n > 400 && (maxx - minx) < 200 && (maxy - miny) < 200) {
      Serial.printf("Offset gyro: gx=%.1f gy=%.1f (LSB)\n", gxOff, gyOff);
      return;
    }
    Serial.println("Robot bergerak saat kalibrasi, ulangi...");
  }
  Serial.println("PERINGATAN: kalibrasi kurang bagus, pakai hasil terakhir");
}

void controlTask(void*) {
  TickType_t last = xTaskGetTickCount();
  uint32_t tPrev = micros();
  float angle = angleFil;
  float integ = 0, leanCur = 0, armTimer = 0, rateF = 0;

  for (;;) {
    vTaskDelayUntil(&last, pdMS_TO_TICKS(LOOP_MS));
    uint32_t now = micros();
    float dt = (now - tPrev) * 1e-6f;
    tPrev = now;
    if (dt <= 0 || dt > 0.05f) dt = LOOP_MS * 1e-3f;

    if (otaBusy) { motorsStop(); continue; }

    if (millis() - lastTest < TEST_TIMEOUT && (testL != 0 || testR != 0)) {
      armed = false;
      setMotor(0, applyDeadzone(testL * maxpwm), invL);
      setMotor(2, applyDeadzone(testR * maxpwm), invR);
      continue;
    }
    if (!imuOk) {
      motorsStop(); armed = false;
      static uint32_t tRetry = 0;
      if (millis() - tRetry > 1000) {
        tRetry = millis();
        if (mpuInit()) {
          calibrateGyro();
          if (mpuRead()) { angle = accelAngle(); angleFil = angle; imuOk = true; }
          tPrev = micros();
        }
      }
      continue;
    }
    if (!mpuRead()) { imuErr++; motorsStop(); continue; }

    float accA = accelAngle();
    float rate = gyroRate();
    rateF += 0.25f * (rate - rateF);
    angle = FILTER_ALPHA * (angle + rate * dt) + (1.0f - FILTER_ALPHA) * accA;
    angleRaw = accA;
    angleFil = angle;

    static uint8_t lc = 0;
    if (++lc >= 4) {
      lc = 0;
      uint32_t k = logN & 511;
      logA[k] = (int16_t)(angle * 100.0f);
      logU[k] = (int16_t)outDbg;
      logS[k] = armed ? 1 : 0;
      logN = logN + 1;
    }

    float rx = remX, ry = remY;
    if (millis() - lastCmd > REMOTE_TIMEOUT) { rx = 0; ry = 0; }

    float t = trim;
    float dev = angle - t;

    if (!armed) {
      motorsStop();
      integ = 0; leanCur = 0;
      if (fabsf(dev) < ARM_ANGLE) {
        armTimer += dt;
        if (armTimer > ARM_TIME) armed = true;
      } else armTimer = 0;
      outDbg = 0;
      continue;
    }
    if (fabsf(dev) > FALL_ANGLE) {
      armed = false; armTimer = 0;
      motorsStop();
      continue;
    }

    float leanTarget = ry * lean;
    float step = LEAN_SLEW * dt;
    if (leanTarget > leanCur + step) leanCur += step;
    else if (leanTarget < leanCur - step) leanCur -= step;
    else leanCur = leanTarget;

    float err = angle - (t + leanCur);
    integ += err * dt;
    float ilim = (ki > 0.001f) ? (I_LIMIT_PWM / ki) : 0;
    if (integ > ilim) integ = ilim;
    if (integ < -ilim) integ = -ilim;

    float u = kp * err + ki * integ + kd * rateF;
    outDbg = u;

    float uL = u + rx * turng;
    float uR = u - rx * turng;

    setMotor(0, applyDeadzone(uL), invL);
    setMotor(2, applyDeadzone(uR), invR);
  }
}

void loadParams() {
  prefs.begin("bal", true);
  for (int i = 0; i < NPARAM; i++)
    *plist[i].ref = prefs.getFloat(plist[i].key, *plist[i].ref);
  invL = prefs.getBool("invL", invL);
  invR = prefs.getBool("invR", invR);
  prefs.end();
}

void saveParams() {
  prefs.begin("bal", false);
  for (int i = 0; i < NPARAM; i++) prefs.putFloat(plist[i].key, *plist[i].ref);
  prefs.end();
}

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="id"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<title>Optimus Bot</title>
<style>
:root{--bg:#0a0e14;--card:#131a24;--card2:#18212e;--line:#223041;--txt:#e8eef6;--mut:#8696ab;--acc:#4c8dff;--ok:#2fd27a;--bad:#ff5d5d;--warn:#ffb74d;--or:#ff9f43}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
body{margin:0 auto;background:var(--bg);color:var(--txt);font-family:system-ui,-apple-system,Segoe UI,Roboto,sans-serif;padding:12px 12px 24px;max-width:480px}
.top{display:flex;align-items:center;justify-content:space-between;margin:2px 2px 10px}
h1{font-size:19px;margin:0;letter-spacing:.3px}h1 span{color:var(--acc)}
.chip{padding:6px 12px;border-radius:999px;font-size:13px;background:#1b2533;border:1px solid var(--line);white-space:nowrap}
.chip.ok{color:var(--ok);border-color:#1e6a42}.chip.bad{color:var(--bad);border-color:#7a2d2d}.chip.warn{color:var(--warn);border-color:#7a5a1f}
.card{background:var(--card);border:1px solid var(--line);border-radius:16px;padding:14px;margin-bottom:12px}
.hero{display:flex;align-items:flex-end;justify-content:space-between;margin-bottom:10px}
.big{font-size:44px;font-weight:700;line-height:1;font-variant-numeric:tabular-nums}
.sub{font-size:12px;color:var(--mut)}
.bar{height:10px;border-radius:6px;background:#1b2533;position:relative;overflow:hidden}
.bar i{position:absolute;top:0;bottom:0;width:6px;left:50%;margin-left:-3px;background:var(--acc);border-radius:3px;transition:left .15s}
.bar b{position:absolute;left:50%;top:0;bottom:0;width:1px;background:#41536b}
.tabs{display:grid;grid-template-columns:repeat(4,1fr);gap:6px;margin-bottom:12px}
.tabs button{padding:11px 2px;border:1px solid var(--line);background:var(--card);color:var(--mut);border-radius:11px;font-size:13px}
.tabs button.on{background:var(--acc);border-color:var(--acc);color:#fff;font-weight:600}
.sec{display:none}.sec.on{display:block}
#pad{width:250px;height:250px;border-radius:50%;background:radial-gradient(circle,#1b2535 0%,#0f1520 72%);border:2px solid var(--acc);margin:6px auto;position:relative;touch-action:none}
#pad:before,#pad:after{content:"";position:absolute;background:#27384e}
#pad:before{left:50%;top:10%;bottom:10%;width:1px}#pad:after{top:50%;left:10%;right:10%;height:1px}
#knob{width:84px;height:84px;border-radius:50%;background:var(--acc);box-shadow:0 4px 18px #4c8dff80;position:absolute;left:83px;top:83px}
.hint{font-size:12px;color:var(--mut);text-align:center;margin-top:8px;line-height:1.5}
button.b{font-size:15px;padding:12px 14px;border:0;border-radius:11px;background:var(--acc);color:#fff}
button.b.g{background:#243246}button.b.r{background:var(--bad)}
.grid{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.hold{padding:18px 6px;border-radius:12px;border:1px solid var(--line);background:#1b2533;color:var(--txt);font-size:15px;touch-action:none;user-select:none;-webkit-user-select:none}
.hold.on{background:var(--ok);color:#06210f;border-color:var(--ok)}
.lbl{font-size:13px;color:var(--mut);margin:12px 0 6px}
input[type=range]{width:100%}
.row{display:flex;align-items:center;justify-content:space-between;margin:8px 0;font-size:14px}
.row input{width:98px;font-size:16px;padding:8px;border-radius:9px;border:1px solid var(--line);background:#0d131b;color:var(--txt)}
a{color:#80aaf0}
canvas{width:100%;height:330px;display:block;border-radius:12px;background:#0d131b;border:1px solid var(--line)}
.lg{display:flex;gap:14px;flex-wrap:wrap;font-size:12px;color:var(--mut);margin:8px 2px}
.lg i{display:inline-block;width:10px;height:10px;border-radius:3px;margin-right:5px;vertical-align:-1px}
.stats{display:grid;grid-template-columns:1fr 1fr 1fr;gap:8px;margin:10px 0}
.stat{background:var(--card2);border-radius:10px;padding:8px 10px}
.stat b{display:block;font-size:17px;font-variant-numeric:tabular-nums}.stat span{font-size:11px;color:var(--mut)}
</style></head><body>

<div class="top"><h1>Optimus <span>Bot</span></h1><div class="chip" id="cSt">status: -</div></div>
<div class="card">
 <div class="hero"><div class="big" id="big">-</div><div class="sub" id="sub">sudut robot</div></div>
 <div class="bar"><b></b><i id="tilt"></i></div>
 <div class="hint" style="margin-top:6px">belakang &lt; tegak &gt; depan</div>
</div>

<div class="tabs">
 <button id="tb_r" class="on" onclick="show('r')">Remote</button>
 <button id="tb_g" onclick="show('g')">Grafik</button>
 <button id="tb_t" onclick="show('t')">Tes Roda</button>
 <button id="tb_u" onclick="show('u')">Tuning</button>
</div>

<div class="sec on" id="s_r"><div class="card">
 <div id="pad"><div id="knob"></div></div>
 <div class="hint">atas = maju &middot; bawah = mundur &middot; kiri/kanan = belok</div>
</div></div>

<div class="sec" id="s_g"><div class="card">
 <canvas id="cv"></canvas>
 <div class="lg"><span><i style="background:var(--acc)"></i>sudut (deg)</span><span><i style="background:var(--or)"></i>keluaran PID (PWM)</span><span><i style="background:#2fd27a55"></i>zona aktif</span><span><i style="background:#8696ab"></i>trim</span></div>
 <div class="stats">
  <div class="stat"><b id="stP">-</b><span>getar sudut (1 dtk)</span></div>
  <div class="stat"><b id="stU">-</b><span>keluaran puncak</span></div>
  <div class="stat"><b id="stN">0</b><span>sampel</span></div>
 </div>
 <div class="grid">
  <button class="b g" id="bFr" onclick="toggleFreeze()">Bekukan</button>
  <button class="b g" onclick="downloadCsv()">Simpan CSV</button>
 </div>
 <label class="hint" style="display:block"><input type="checkbox" id="auto" checked> bekukan otomatis saat robot jatuh</label>
 <div class="hint">Buka tab ini, lepas robot sampai jatuh. Grafik berhenti sendiri di saat jatuh, jadi kamu bisa lihat apa yang terjadi di detik terakhir.</div>
</div></div>

<div class="sec" id="s_t"><div class="card">
 <div class="chip warn" style="display:inline-block;margin-bottom:6px">Angkat robot, roda jangan menyentuh meja</div>
 <div class="lbl">Kecepatan tes: <b id="spv">50</b>%</div>
 <input type="range" id="spd" min="20" max="100" value="50" oninput="$('spv').innerText=this.value">
 <div class="lbl">Roda kiri</div>
 <div class="grid"><button class="hold" id="kM">Maju</button><button class="hold" id="kB">Mundur</button></div>
 <div class="lbl">Roda kanan</div>
 <div class="grid"><button class="hold" id="rM">Maju</button><button class="hold" id="rB">Mundur</button></div>
 <div class="lbl">Keduanya</div>
 <div class="grid"><button class="hold" id="aM">Maju</button><button class="hold" id="aB">Mundur</button></div>
 <div class="hint">Tahan untuk memutar, lepas untuk berhenti. Maju = roda berputar ke depan robot.</div>
 <div class="lbl">Kalau satu roda arahnya salah, balik di sini (tersimpan otomatis):</div>
 <div class="grid"><button class="b g" id="ivL" onclick="flip('l')">Balik roda kiri</button><button class="b g" id="ivR" onclick="flip('r')">Balik roda kanan</button></div>
</div></div>

<div class="sec" id="s_u"><div class="card">
 <div id="tune"></div>
 <div style="display:flex;gap:8px;flex-wrap:wrap;margin-top:12px">
  <button class="b" onclick="send()">Kirim</button>
  <button class="b g" onclick="fetch('/save')">Simpan</button>
  <button class="b g" onclick="zero()">Set titik seimbang</button>
 </div>
 <p class="hint"><a href="/update">Update firmware (OTA)</a></p>
</div></div>

<script>
const $=id=>document.getElementById(id);
const ARM=7;let curTab='r';
function show(t){['r','g','t','u'].forEach(k=>{$('s_'+k).classList.toggle('on',k==t);$('tb_'+k).classList.toggle('on',k==t)});curTab=t;if(t=='g')setTimeout(draw,30)}

const R=125,K=42;let x=0,y=0,busy=false;
const pad=$('pad'),knob=$('knob');
function mv(e){const r=pad.getBoundingClientRect();let dx=e.clientX-(r.left+R),dy=e.clientY-(r.top+R);
 const d=Math.hypot(dx,dy),m=R-K;if(d>m){dx*=m/d;dy*=m/d}
 knob.style.left=(R-K+dx)+'px';knob.style.top=(R-K+dy)+'px';x=+(dx/m).toFixed(2);y=+(-dy/m).toFixed(2)}
function rel(){knob.style.left=(R-K)+'px';knob.style.top=(R-K)+'px';x=0;y=0}
pad.addEventListener('pointerdown',e=>{pad.setPointerCapture(e.pointerId);mv(e)});
pad.addEventListener('pointermove',e=>{if(e.buttons)mv(e)});
pad.addEventListener('pointerup',rel);pad.addEventListener('pointercancel',rel);
setInterval(()=>{if(busy||curTab!='r')return;busy=true;
 fetch('/c?x='+x+'&y='+y).catch(()=>{}).finally(()=>busy=false)},70);

let tl=0,tr=0;const sp=()=>$('spd').value/100;
function hold(id,l,r){const b=$(id);
 const on=e=>{e.preventDefault();b.setPointerCapture(e.pointerId);tl=l*sp();tr=r*sp();b.classList.add('on');fetch('/t?l='+tl+'&r='+tr).catch(()=>{})};
 const off=()=>{tl=0;tr=0;b.classList.remove('on');fetch('/t?l=0&r=0').catch(()=>{})};
 b.addEventListener('pointerdown',on);b.addEventListener('pointerup',off);b.addEventListener('pointercancel',off);b.addEventListener('lostpointercapture',off)}
hold('kM',1,0);hold('kB',-1,0);hold('rM',0,1);hold('rB',0,-1);hold('aM',1,1);hold('aB',-1,-1);
setInterval(()=>{if(tl||tr)fetch('/t?l='+tl+'&r='+tr).catch(()=>{})},100);

let iv={l:0,r:0};
function showIv(){$('ivL').innerText='Roda kiri: '+(iv.l?'DIBALIK':'normal');$('ivR').innerText='Roda kanan: '+(iv.r?'DIBALIK':'normal')}
function flip(w){const n=iv[w]?0:1;fetch('/inv?'+w+'='+n).then(r=>r.json()).then(j=>{iv=j;showIv()})}
fetch('/inv').then(r=>r.json()).then(j=>{iv=j;showIv()}).catch(()=>{});

let seq=0,A=[],U=[],S=[],frozen=false,trimV=0;const MAXN=1000;
function setFreeze(f){frozen=f;$('bFr').innerText=f?'Lanjut':'Bekukan'}
function toggleFreeze(){setFreeze(!frozen)}

setInterval(()=>{fetch('/s').then(r=>r.json()).then(j=>{
 $('big').innerText=j.a.toFixed(1)+'°';
 const c=$('cSt');
 if(!j.imu){c.innerText='sensor tidak terdeteksi';c.className='chip bad'}
 else if(j.armed){c.innerText='AKTIF';c.className='chip ok'}
 else{c.innerText='mati (tegakkan robot)';c.className='chip warn'}
 const v=Math.max(-30,Math.min(30,j.a));$('tilt').style.left=(50+v/30*48)+'%'})
 .catch(()=>{$('cSt').innerText='terputus';$('cSt').className='chip bad'})},500);

function pollLog(){
 if(curTab!='g'||frozen)return;
 fetch('/d?s='+seq).then(r=>r.json()).then(j=>{
  if(j.n<seq){A=[];U=[];S=[]}
  const prev=S.length?S[S.length-1]:null;
  j.a.forEach((v,i)=>{A.push(v/100);U.push(j.u[i]);S.push(j.s[i])});
  seq=j.n;
  while(A.length>MAXN){A.shift();U.shift();S.shift()}
  if($('auto').checked&&prev===1&&j.s.indexOf(0)>=0)setFreeze(true);
  if(j.a.length){const l=A[A.length-1];$('big').innerText=l.toFixed(1)+'°'}
  draw()}).catch(()=>{})}
setInterval(pollLog,250);

function draw(){
 const c=$('cv');if(!c||curTab!='g')return;
 const dpr=window.devicePixelRatio||1,W=c.clientWidth,H=c.clientHeight;
 if(c.width!=W*dpr||c.height!=H*dpr){c.width=W*dpr;c.height=H*dpr}
 const g=c.getContext('2d');g.setTransform(dpr,0,0,dpr,0,0);g.clearRect(0,0,W,H);
 const L=34,Rr=8,n=A.length;
 const h1=H*0.56,h2=H*0.30,y1=8,y2=y1+h1+22;
 g.font='10px sans-serif';g.textBaseline='middle';
 if(n<2){g.fillStyle='#8696ab';g.textAlign='center';g.fillText('menunggu data...',W/2,H/2);return}
 const w=W-L-Rr,X=i=>L+(i+MAXN-n)*w/(MAXN-1);
 let lo=Math.min(trimV-3,...A),hi=Math.max(trimV+3,...A);
 if(hi-lo<14){const m=(hi+lo)/2;lo=m-7;hi=m+7}
 const Ya=v=>y1+h1-(v-lo)/(hi-lo)*h1;
 g.fillStyle='#2fd27a22';const za=Ya(Math.min(hi,trimV+ARM)),zb=Ya(Math.max(lo,trimV-ARM));g.fillRect(L,za,w,zb-za);
 g.strokeStyle='#22303f';g.lineWidth=1;g.fillStyle='#8696ab';g.textAlign='right';
 for(let k=0;k<=4;k++){const v=lo+(hi-lo)*k/4,yy=Ya(v);g.beginPath();g.moveTo(L,yy);g.lineTo(L+w,yy);g.stroke();g.fillText(v.toFixed(0),L-4,yy)}
 g.strokeStyle='#8696ab';g.setLineDash([5,4]);g.beginPath();g.moveTo(L,Ya(trimV));g.lineTo(L+w,Ya(trimV));g.stroke();g.setLineDash([]);
 g.strokeStyle='#4c8dff';g.lineWidth=2;g.beginPath();A.forEach((v,i)=>{const px=X(i),py=Ya(v);i?g.lineTo(px,py):g.moveTo(px,py)});g.stroke();
 const Yu=v=>y2+h2-(v+255)/510*h2;
 g.lineWidth=1;g.strokeStyle='#22303f';g.fillStyle='#8696ab';
 [-255,0,255].forEach(v=>{const yy=Yu(v);g.beginPath();g.moveTo(L,yy);g.lineTo(L+w,yy);g.stroke();g.fillText(v,L-4,yy)});
 g.strokeStyle='#ff9f43';g.lineWidth=1.6;g.beginPath();U.forEach((v,i)=>{const px=X(i),py=Yu(Math.max(-255,Math.min(255,v)));i?g.lineTo(px,py):g.moveTo(px,py)});g.stroke();
 g.fillStyle='#ff5d5d88';for(let i=0;i<n;i++){if(!S[i]){g.fillRect(X(i),H-6,Math.max(1,w/MAXN),4)}}
 g.fillStyle='#8696ab';g.textAlign='left';g.fillText('-'+(MAXN*0.02).toFixed(0)+' dtk',L,H-14);g.textAlign='right';g.fillText('sekarang',L+w,H-14);
 const t=A.slice(-50),p=Math.max(...t)-Math.min(...t);
 $('stP').innerText=p.toFixed(1)+'°';$('stU').innerText=Math.max(...U.slice(-50).map(Math.abs));$('stN').innerText=n}
window.addEventListener('resize',draw);

function downloadCsv(){let t='t_ms,angle_deg,output_pwm,armed\n';
 A.forEach((v,i)=>{t+=(i*20)+','+v.toFixed(2)+','+U[i]+','+S[i]+'\n'});
 const b=new Blob([t],{type:'text/csv'}),a=document.createElement('a');
 a.href=URL.createObjectURL(b);a.download='optimus_log.csv';a.click()}

const names=[['kp','Kp',0.5],['ki','Ki',0.1],['kd','Kd',0.05],['trim','Trim (deg)',0.1],
 ['minpwm','Min PWM',1],['maxpwm','Max PWM',5],['lean','Condong maju (deg)',0.5],['turn','Kekuatan belok',5]];
const tune=$('tune');
names.forEach(n=>{const d=document.createElement('div');d.className='row';
 d.innerHTML='<span>'+n[1]+'</span><input type="number" id="'+n[0]+'" step="'+n[2]+'">';tune.appendChild(d)});
function load(){fetch('/p').then(r=>r.json()).then(j=>{names.forEach(n=>$(n[0]).value=j[n[0]]);trimV=+j.trim})}
function send(){let q=names.map(n=>n[0]+'='+$(n[0]).value).join('&');fetch('/p?'+q).then(()=>load())}
function zero(){fetch('/zero').then(()=>load())}
load();
</script></body></html>
)rawliteral";

String paramsJson() {
  String s = "{";
  for (int i = 0; i < NPARAM; i++) {
    if (i) s += ",";
    s += "\"" + String(plist[i].key) + "\":" + String(*plist[i].ref, 3);
  }
  return s + "}";
}

void handleRoot() { server.send_P(200, "text/html", PAGE); }

void handleCmd() {
  remX = constrain(server.arg("x").toFloat(), -1.0f, 1.0f);
  remY = constrain(server.arg("y").toFloat(), -1.0f, 1.0f);
  lastCmd = millis();
  server.send(200, "text/plain", "ok");
}

void handleStatus() {
  char b[96];
  snprintf(b, sizeof(b), "{\"a\":%.2f,\"armed\":%d,\"err\":%lu,\"imu\":%d}",
           (float)angleFil, armed ? 1 : 0, (unsigned long)imuErr, imuOk ? 1 : 0);
  server.send(200, "application/json", b);
}

void handleParams() {
  for (int i = 0; i < NPARAM; i++)
    if (server.hasArg(plist[i].key)) *plist[i].ref = server.arg(plist[i].key).toFloat();
  server.send(200, "application/json", paramsJson());
}

void handleTest() {
  testL = constrain(server.arg("l").toFloat(), -1.0f, 1.0f);
  testR = constrain(server.arg("r").toFloat(), -1.0f, 1.0f);
  lastTest = millis();
  server.send(200, "text/plain", "ok");
}

void handleInv() {
  if (server.hasArg("l")) invL = server.arg("l").toInt() != 0;
  if (server.hasArg("r")) invR = server.arg("r").toInt() != 0;
  prefs.begin("bal", false);
  prefs.putBool("invL", invL);
  prefs.putBool("invR", invR);
  prefs.end();
  char b[40];
  snprintf(b, sizeof(b), "{\"l\":%d,\"r\":%d}", invL ? 1 : 0, invR ? 1 : 0);
  server.send(200, "application/json", b);
}

void handleLog() {
  uint32_t n = logN;
  uint32_t from = (uint32_t)server.arg("s").toInt();
  if (from > n) from = (n > 200) ? n - 200 : 0;
  if (n - from > 250) from = n - 250;
  String o;
  o.reserve(64 + (n - from) * 20);
  o = "{\"n\":" + String(n) + ",\"a\":[";
  for (uint32_t i = from; i < n; i++) { if (i > from) o += ','; o += String(logA[i & 511]); }
  o += "],\"u\":[";
  for (uint32_t i = from; i < n; i++) { if (i > from) o += ','; o += String(logU[i & 511]); }
  o += "],\"s\":[";
  for (uint32_t i = from; i < n; i++) { if (i > from) o += ','; o += String(logS[i & 511]); }
  o += "]}";
  server.send(200, "application/json", o);
}

void handleSave() { saveParams(); server.send(200, "text/plain", "tersimpan"); }

void handleZero() {
  trim = angleFil;
  server.send(200, "text/plain", "ok");
}

const char OTA_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Update Firmware</title></head><body style="font-family:sans-serif;padding:16px">
<h3>Update Firmware</h3>
<p>Pilih file <b>.bin</b> hasil Export Compiled Binary, lalu Upload. Robot restart sendiri.</p>
<form method="POST" action="/update" enctype="multipart/form-data">
<input type="file" name="fw" accept=".bin"><br><br><input type="submit" value="Upload"></form>
</body></html>
)rawliteral";

void handleUpdatePage() { server.send_P(200, "text/html", OTA_PAGE); }

void handleUpdateDone() {
  bool ok = !Update.hasError();
  server.sendHeader("Connection", "close");
  server.send(200, "text/plain", ok ? "Berhasil, robot restart..." : "GAGAL, coba lagi");
  delay(500);
  if (ok) ESP.restart(); else otaBusy = false;
}

void handleUpdateUpload() {
  HTTPUpload& up = server.upload();
  if (up.status == UPLOAD_FILE_START) {
    otaBusy = true; armed = false; motorsStop();
    Update.begin(UPDATE_SIZE_UNKNOWN);
  } else if (up.status == UPLOAD_FILE_WRITE) {
    Update.write(up.buf, up.currentSize);
  } else if (up.status == UPLOAD_FILE_END) {
    Update.end(true);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  pwmInit();
  motorsStop();

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);
  Wire.setTimeOut(5);

  loadParams();

  if (mpuInit()) {
    calibrateGyro();
    mpuRead();
    angleFil = accelAngle();
    imuOk = true;
  } else {
    Serial.println("MPU6050 TIDAK TERDETEKSI. WiFi tetap menyala, sensor dicoba lagi tiap 1 detik.");
  }

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS, 6, 0, 2);
  WiFi.setSleep(false);
  Serial.print("WiFi AP: "); Serial.print(AP_SSID);
  Serial.print("  IP: "); Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/c", handleCmd);
  server.on("/s", handleStatus);
  server.on("/p", handleParams);
  server.on("/t", handleTest);
  server.on("/d", handleLog);
  server.on("/inv", handleInv);
  server.on("/save", handleSave);
  server.on("/zero", handleZero);
  server.on("/update", HTTP_GET, handleUpdatePage);
  server.on("/update", HTTP_POST, handleUpdateDone, handleUpdateUpload);
  server.begin();

  xTaskCreatePinnedToCore(controlTask, "ctrl", 4096, NULL, 5, NULL, 1);
  Serial.println("Siap. Tegakkan robot di titik seimbang.");
}

void loop() {
  server.handleClient();
  if (imuOk) digitalWrite(PIN_LED, armed ? HIGH : LOW);
  else digitalWrite(PIN_LED, (millis() / 150) % 2);

  static uint32_t tPlot = 0;
  if (millis() - tPlot >= 20) {
    tPlot = millis();
    Serial.printf("raw:%.2f,filtered:%.2f,output:%.0f\n",
                  (float)angleRaw, (float)angleFil, (float)outDbg);
  }
}
