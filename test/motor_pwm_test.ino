#include <Arduino.h>

#define PIN_L_IA 25
#define PIN_L_IB 26
#define PIN_R_IA 32
#define PIN_R_IB 33
#define PWM_FREQ 5000
#define PWM_RES 8

const int pwmPins[4] = {PIN_L_IA, PIN_L_IB, PIN_R_IA, PIN_R_IB};
const bool MOTOR_L_INV = false;
const bool MOTOR_R_INV = true;

void pwmInit() {
  for (int i = 0; i < 4; i++) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(pwmPins[i], PWM_FREQ, PWM_RES);
    ledcWrite(pwmPins[i], 0);
#else
    ledcSetup(i, PWM_FREQ, PWM_RES);
    ledcAttachPin(pwmPins[i], i);
    ledcWrite(i, 0);
#endif
  }
}

void pwmWriteMotorPin(int index, int duty) {
  duty = constrain(duty, 0, 255);
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(pwmPins[index], duty);
#else
  ledcWrite(index, duty);
#endif
}

void setMotor(int index, int speed, bool invert) {
  if (invert) speed = -speed;
  speed = constrain(speed, -255, 255);

  if (speed > 0) {
    pwmWriteMotorPin(index, speed);
    pwmWriteMotorPin(index + 1, 0);
  } else if (speed < 0) {
    pwmWriteMotorPin(index, 0);
    pwmWriteMotorPin(index + 1, -speed);
  } else {
    pwmWriteMotorPin(index, 0);
    pwmWriteMotorPin(index + 1, 0);
  }
}

void stopMotors() {
  setMotor(0, 0, false);
  setMotor(2, 0, false);
}

void runCommand(String command) {
  command.trim();
  command.toUpperCase();

  if (command == "S") {
    stopMotors();
    Serial.println("Semua motor berhenti.");
    return;
  }

  int separator = command.indexOf(' ');
  String action = separator >= 0 ? command.substring(0, separator) : command;
  int pwm = separator >= 0 ? command.substring(separator + 1).toInt() : 100;
  pwm = constrain(pwm, 0, 255);

  if (action == "L+") setMotor(0, pwm, MOTOR_L_INV);
  else if (action == "L-") setMotor(0, -pwm, MOTOR_L_INV);
  else if (action == "R+") setMotor(2, pwm, MOTOR_R_INV);
  else if (action == "R-") setMotor(2, -pwm, MOTOR_R_INV);
  else if (action == "B+") {
    setMotor(0, pwm, MOTOR_L_INV);
    setMotor(2, pwm, MOTOR_R_INV);
  } else if (action == "B-") {
    setMotor(0, -pwm, MOTOR_L_INV);
    setMotor(2, -pwm, MOTOR_R_INV);
  } else {
    Serial.println("Perintah tidak dikenal. Gunakan L+, L-, R+, R-, B+, B-, atau S.");
    return;
  }

  Serial.printf("Perintah %s, PWM=%d\n", action.c_str(), pwm);
}

void setup() {
  Serial.begin(115200);
  pwmInit();
  stopMotors();

  Serial.println("\n=== TES PWM MOTOR ===");
  Serial.println("Pastikan robot terangkat dan roda bebas berputar.");
  Serial.println("Ketik: L+ 80 | L- 80 | R+ 80 | R- 80 | B+ 80 | B- 80 | S");
}

void loop() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    runCommand(command);
  }
}
