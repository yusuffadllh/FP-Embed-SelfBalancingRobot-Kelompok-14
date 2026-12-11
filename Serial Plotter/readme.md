
# SELF-BALANCING ROBOT

> Final Proyek Praktikum Sistem Tertanam – Departemen Teknik Komputer

---

## 1. Judul dan Identitas Kelompok

**Judul Proyek:** Self-Balancing Robot  
**Nomor Kelompok:** 14 

### Anggota Kelompok

<div align="center">

| No. | Nama Lengkap | NRP |
|:---:|---|:---:|
| 1 | Yusuf Fadilah Pradana Utama | 5024241025 |
| 2 | Athaya Ahmad Farrel Hatrian | 5024241068 |
| 3 | Alvis Shohan Fawwaz Nizar | 5024241019 |

</div>

---

## 2. Latar Belakang dan Tujuan

### 2.1 Latar Belakang

Self-Balancing Robot merupakan robot beroda dua yang menggunakan prinsip **Inverted Pendulum**, yaitu sistem pendulum terbalik yang secara alami tidak stabil. Robot harus mampu mempertahankan posisi tegak dengan melakukan penyesuaian kecepatan dan arah putaran motor secara terus-menerus.

Ketidakseimbangan robot dideteksi menggunakan sensor Inertial Measurement Unit (IMU) yang membaca perubahan sudut kemiringan. Data sensor kemudian diproses oleh mikrokontroler untuk menghasilkan sinyal kendali pada motor sehingga robot dapat mempertahankan keseimbangannya.

### 2.2 Tujuan

Tujuan dari pembuatan proyek ini adalah:

1. Merancang dan membangun robot self-balancing dengan dua roda.
2. Mengimplementasikan pembacaan sensor IMU untuk mendeteksi sudut kemiringan robot.
3. Menerapkan algoritma filtering untuk mengurangi noise pada pembacaan sensor.
4. Mengimplementasikan sistem kendali untuk mempertahankan keseimbangan robot.
5. Menguji kemampuan robot dalam mempertahankan keseimbangan dan berjalan maju pada lintasan.

### 2.3 Target Performa

<div align="center">

| Parameter | Target |
|---|---|
| Kemampuan balancing | Seimbang secara mandiri |
| Jarak tempuh | Minimal 5 meter |
| Kecepatan maju | 0,5 m/s |
| Kondisi robot | Tidak terjatuh selama pengujian |
| Permukaan lintasan | Lantai datar dan rata |

</div>

---

## 3. Spesifikasi Hardware dan Bill of Materials (BOM)

### 3.1 Spesifikasi Hardware

Berikut merupakan spesifikasi komponen yang digunakan dalam pembuatan Self-Balancing Robot.

<div align="center">

| No. | Komponen | Spesifikasi | Jumlah |
|:---:|---|---|:---:|
| 1 | Mikrokontroler | ESP32 Dev Kit V1 | 1 |
| 2 | Sensor IMU | MPU6050 | 1 |
| 3 | Motor Driver | L9110S | 2 |
| 4 | Motor DC | TT Geared DC Gearbox Kuning | 2 |
| 5 | Baterai | 2x 18650 3,7v 4800mAh | 1 set |
| 6 | Rangka / Sasis | 3D Print | 1 set|
| 7 | Roda | Roda TT Motor (65mm) | 2 |
| 8 | Kapasitor | Elco Kapasitor 470µF 35v | 1 |
| 9 | Stepdown| LM2596 Adjustable DC-DC | 1 |
| 10 | Sakelar | Saklar Rocker Switch 2 pin On-Off | 1 |
| 11 | Kabel dan konektor | Kabel AWG 24 | Secukupnya |
| 12 | Baterai Holder | Holder 18650 x2 Tipe Seri | 1 |
| 13 | PCB | PCB 5cm x 7cm | 1 |

</div>

### 3.2 Bill of Materials (BOM)

<div align="center">

| No. | Nama Komponen | Jumlah | Harga Satuan (Rp) | Subtotal (Rp) |
|:---:|---|:---:|---:|---:|
| 1 | ESP32 Devkit v1 | 1 | Rp 90.000 | Rp 90.000 |
| 2 | MPU6050 | 1 | Rp 28.000 | Rp 28.000 |
| 3 | PCB | 1 | Rp 5.000 | Rp 5.000 |
| 4 | Motor Driver L9110s | 2 | Rp 15.000 | Rp 30.000 |
| 5 | TT Geared DC Gearbox Kuning | 2 | Rp 16.000 | Rp 32.000 |
| 6 | 2x 18650 3,7v 4800mAh | 2 | Rp 15.000 | Rp 30.000 |
| 7 | Roda TT Motor | 2 | Rp 8.000 | Rp 16.000 |
| 8 | Elco Kapasitor 470µF 35v | 1 | Rp 700 | Rp 7000 |
| 9 | LM2596 Adjustable DC-DC  | 1 | Rp 15.000 | Rp 15.000 |
| 10 | Saklar Rocker Switch 2 pin On-Off | 1 | Rp 500 | Rp 500 |
| 11 | Kabel AWG 24 | 5 | Rp 5.000 | Rp 25.000 |
| 12 | Holder 18650 x2 Tipe Seri | 1 | Rp 6.000 | Rp 6.000 |
| | **TOTAL BIAYA** | | | **Rp 284.000** |

</div>

---

## 4. Arsitektur Sistem dan Wiring Diagram

### 4.1 Blok Diagram Sistem

<div align="center">

</div>

Gambar berikut menunjukkan arsitektur umum sistem Self-Balancing Robot.

<div align="center">

<p><b>Arsitektur Sistem Rangkaian</b></p>
<img width="450" alt="diagram blok" src="https://github.com/user-attachments/assets/be2090f0-52ad-4a25-b352-bfb6c53252ca" />

</div>

**Alur kerja sistem:**

1. Sensor IMU membaca data percepatan dan kecepatan sudut robot.
2. Mikrokontroler menerima data sensor dan melakukan proses filtering.
3. Algoritma kontrol menghitung nilai koreksi berdasarkan sudut aktual dan setpoint.
4. Motor driver menerima sinyal PWM dan arah putaran dari mikrokontroler.
5. Motor DC bergerak untuk mengoreksi kemiringan robot.
6. Proses berlangsung secara berulang untuk mempertahankan keseimbangan.

### 4.2 Skematik Rangkaian / Wiring Diagram



<div align="center">

<p><b>Skematik Rangkaian</b></p>
<img width="450" alt="diagram power management" src="https://github.com/user-attachments/assets/49e09654-63d9-41c4-a917-256f1b5efee8" />


</div>

### 4.3 Tabel Pinout

Berikut merupakan konfigurasi pin yang digunakan pada rangkaian.

<div align="center">

| No. | Komponen | Pin Komponen | Pin Mikrokontroler |
|:---:|---|---|---|
| 1 | MPU6050 | SDA | GPIO 22 |
| 2 | MPU6050 | SCL | GPIO 21 |
| 3 | MPU6050 | VCC | 3v3 ESP32 |
| 4 | MPU6050 | GND | Common GND |
| 5 | MPU6050 | AD0 | Common GND |
| 6 | Motor Driver 1 | A-IA  | GPIO 25 |
| 7 | Motor Driver 1 | A-IB | GPIO 26 |
| 8 | Motor Driver 1 | GND | Common GND |
| 9 | Motor Driver 2 | A-IA |  GPIO 32 |
| 10 | Motor Driver 2 | A-IB | GPIO 33 |
| 11 | Motor Driver 2 | GND | Common GND |

</div>

### 4.4 Power Management

Sistem catu daya dirancang untuk memisahkan kebutuhan daya logika dan daya motor agar gangguan listrik dari motor tidak memengaruhi kestabilan mikrokontroler dan sensor.

<div align="center">

| Bagian | Sumber Tegangan | Keterangan |
|---|---|---|
| Mikrokontroler | Baterai melewati stepdown 5v | Daya logika |
| Sensor IMU | 3v dari ESP32 | Daya sensor |
| Motor Driver | Baterai 3,7v x2 | Daya motor |
| Motor DC | Baterai 3,7v x2 | Daya aktuator |

</div>

**Skema distribusi daya:**

- Baterai menjadi sumber daya utama sistem.
- Jalur daya logika menggunakan regulator/stepdown sesuai kebutuhan mikrokontroler dan sensor.
- Ground sistem memiliki referensi bersama (common ground).

---



## 5. Implementasi Metode (Inti Teknis)

### 5.1 Data Akuisisi dan Filtering

Sensor IMU yang digunakan adalah MPU6050 untuk memperoleh informasi orientasi dan pergerakan robot melalui accelerometer dan gyroscope. Data sensor dibaca oleh ESP32 menggunakan komunikasi I2C.

**Accelerometer:**
- Mengukur percepatan pada sumbu X, Y, dan Z.
- Digunakan untuk memperkirakan sudut kemiringan robot berdasarkan arah gravitasi.
- Memiliki kelemahan berupa noise akibat getaran mekanis dan percepatan gerak robot.

**Gyroscope:**
- Mengukur kecepatan sudut pada sumbu X, Y, dan Z.
- Digunakan untuk memperkirakan perubahan sudut melalui integrasi kecepatan sudut terhadap waktu.
- Memiliki kelemahan berupa drift akibat akumulasi kesalahan pembacaan.
- Dilakukan kalibrasi untuk memperoleh nilai offset sensor sebelum sistem kontrol dijalankan.

#### Metode Filtering

Metode filtering yang digunakan adalah **Complementary Filter**. Metode ini menggabungkan data accelerometer dan gyroscope untuk memperoleh estimasi sudut kemiringan yang lebih stabil.

Accelerometer digunakan sebagai referensi sudut berdasarkan gravitasi, sedangkan gyroscope digunakan untuk mendeteksi perubahan sudut secara responsif. Program juga menerapkan Low-Pass Filter pada data kecepatan sudut gyroscope untuk mengurangi noise sebelum digunakan dalam perhitungan kontrol.

**Rumus Complementary Filter:**

```text
Angle = α × (Angle_prev + Gyro × dt)
      + (1 - α) × AccelAngle
```

**Rumus Low-Pass Filter Gyroscope:**

```text
RateFiltered = RateFiltered_prev
             + β × (Rate - RateFiltered_prev)
```

Keterangan:

- `Angle` : Sudut hasil filtering.
- `α` : Koefisien Complementary Filter.
- `Angle_prev` : Sudut hasil perhitungan sebelumnya.
- `Gyro` : Kecepatan sudut dari gyroscope.
- `dt` : Interval waktu pembacaan sensor.
- `AccelAngle` : Sudut berdasarkan accelerometer.
- `RateFiltered` : Kecepatan sudut hasil filtering.
- `Rate` : Kecepatan sudut gyroscope sebelum filtering.
- `β` : Koefisien Low-Pass Filter.

**Parameter Filtering:**

<div align="center">
      
| Parameter | Nilai |
|---|---|
| Metode filtering | Complementary Filter |
| Koefisien α | 0,99 |
| Koefisien Low-Pass Filter (β) | 0,25 |
| Sensor IMU | MPU6050 |
| Gyroscope Full Scale | ±500 °/s |
| Accelerometer Full Scale | ±2 g |
| Sampling time | 5 ms |
| Frekuensi I2C | 400 kHz |

</div>

### 5.2 Sistem Kontrol

Sistem kendali digunakan untuk mempertahankan posisi robot agar tetap tegak dengan mengatur arah dan kecepatan putaran kedua motor DC.

Metode kontrol yang digunakan adalah **PID (Proportional-Integral-Derivative)**. Algoritma PID menghitung nilai koreksi berdasarkan selisih antara sudut aktual robot dengan titik keseimbangan yang telah ditentukan.

#### Algoritma PID

Perhitungan error pada program:

```text
Error = ActualAngle - (Trim + Lean)
```

Perhitungan komponen PID:

```text
Integral = Integral_prev + Error × dt

Output = Kp × Error
       + Ki × Integral
       + Kd × RateFiltered
```

Keterangan:

- `Kp` : Konstanta Proportional.
- `Ki` : Konstanta Integral.
- `Kd` : Konstanta Derivative.
- `Error` : Selisih sudut aktual dengan target keseimbangan.
- `ActualAngle` : Sudut aktual hasil filtering.
- `Trim` : Koreksi sudut keseimbangan hasil kalibrasi.
- `Lean` : Sudut kemiringan tambahan untuk perintah gerakan maju atau mundur.
- `Integral` : Akumulasi error terhadap waktu.
- `RateFiltered` : Kecepatan sudut gyroscope yang telah difilter.
- `Output` : Nilai koreksi untuk pengendalian motor.

Pada implementasinya, komponen derivative menggunakan kecepatan sudut gyroscope yang telah difilter, bukan perhitungan turunan numerik dari error.

Program juga menerapkan pembatasan nilai integral (Integral Clamping) untuk mencegah akumulasi integral yang berlebihan.

#### Parameter Kontrol Akhir

Berikut merupakan nilai parameter default yang digunakan dalam program.

<div align="center">

| Parameter | Nilai |
|---|---:|
| Kp | 20,0 |
| Ki | 2,0 |
| Kd | 1,0 |
| Setpoint / Trim | 0,0° |
| Minimum PWM | 40 |
| Maximum PWM | 190 |
| Lean | 3,0° |
| Turn Gain | 50,0 |
| Sampling time | 5 ms |
| PWM Frequency | 5.000 Hz |
| PWM Resolution | 8 bit |

</div>

#### Proses Tuning

Proses tuning dilakukan melalui beberapa tahapan:

1. Menentukan nilai awal parameter kontrol berdasarkan konfigurasi default program.
2. Menguji respons robot ketika mengalami perubahan sudut kemiringan.
3. Menyesuaikan nilai Kp untuk memperoleh respons koreksi.
4. Menyesuaikan nilai Kd untuk membantu mengurangi osilasi.
5. Menyesuaikan nilai Ki untuk mengoreksi kesalahan yang masih tersisa.
6. Melakukan pengujian berulang hingga diperoleh keseimbangan yang lebih stabil.

---

## 7. Analisis Kendala dan Evaluasi

Selama proses perancangan, perakitan, dan pengujian, terdapat beberapa kendala teknis yang ditemukan. Kendala tersebut berkaitan dengan aspek mekanis, elektronik, dan perangkat lunak.

| No. | Kendala | Penyebab | Solusi yang Diterapkan |
|:---:|---|---|---|
| 1 | Deadzone motor | Motor tidak merespons PWM pada nilai rendah. | Menerapkan fungsi kompensasi deadzone dengan pengaturan minimum PWM agar motor dapat bergerak pada nilai keluaran rendah. |
| 2 | Getaran pada IMU | Getaran mekanis dari motor dan rangka memengaruhi pembacaan sensor. | Memasang sensor IMU pada dudukan yang kokoh serta menggunakan Complementary Filter dan Low-Pass Filter untuk mengurangi noise. |
| 3 | Titik berat terlalu tinggi | Distribusi massa komponen kurang optimal. | Menempatkan baterai dan komponen yang lebih berat pada bagian bawah rangka agar titik berat robot lebih rendah. |
| 4 | Penurunan tegangan baterai | Beban motor menyebabkan perubahan dan penurunan tegangan suplai. | Memisahkan jalur daya logika dan daya motor serta memasang kapasitor 470 µF pada jalur suplai. |
| 5 | Robot mengalami osilasi | Parameter kontrol belum sesuai dengan karakteristik mekanis robot. | Melakukan penyesuaian parameter Kp, Ki, dan Kd secara bertahap. |

### 7.1 Evaluasi Mekanis

Evaluasi mekanis dilakukan terhadap struktur sasis, posisi baterai, posisi sensor IMU, distribusi berat, pemasangan motor, dan roda. Penempatan komponen berat pada bagian bawah rangka bertujuan untuk memperoleh distribusi massa yang lebih baik. Selain itu, pemasangan sensor IMU perlu diperhatikan agar sensor terpasang dengan kokoh dan tidak mudah mengalami pergeseran akibat getaran motor.

### 7.2 Evaluasi Elektronik

Evaluasi elektronik berfokus pada kestabilan sistem kelistrikan, koneksi wiring, pembacaan sensor, dan kinerja motor driver.

Sistem menggunakan ESP32 sebagai mikrokontroler utama, MPU6050 sebagai sensor IMU, serta dua modul L9110S untuk mengendalikan motor DC kiri dan kanan.

Distribusi daya menggunakan baterai 2x18650 sebagai sumber utama. Jalur daya logika menggunakan LM2596 yang diatur pada keluaran 5,0 V untuk ESP32, sedangkan jalur daya motor disalurkan melalui baterai menuju kedua motor driver.

Kapasitor 470 µF dipasang pada jalur suplai untuk membantu meredam perubahan tegangan. Seluruh komponen menggunakan referensi ground yang sama (Common Ground).

### 7.3 Evaluasi Software

Evaluasi perangkat lunak berfokus pada kestabilan pembacaan sensor, proses filtering, parameter kontrol, sampling time, dan respons motor.

Complementary Filter digunakan untuk memperoleh estimasi sudut yang lebih stabil dengan menggabungkan data accelerometer dan gyroscope. Selain itu, Low-Pass Filter diterapkan pada data kecepatan sudut gyroscope untuk mengurangi noise.

PID Controller dijalankan menggunakan interval kontrol sebesar 5 ms. Penyesuaian parameter kontrol dilakukan untuk memperoleh respons motor yang sesuai dengan perubahan sudut kemiringan robot.

---

## 8. Kesimpulan dan Video Demonstrasi

### 8.1 Kesimpulan

Berdasarkan proses perancangan, implementasi, dan pengujian yang telah dilakukan, dapat disimpulkan bahwa:

1. Robot berhasil dirancang menggunakan ESP32 sebagai pusat pengendali, MPU6050 sebagai sensor pendeteksi kemiringan, serta dua modul L9110S untuk mengendalikan motor DC kiri dan kanan.
2. Pengolahan data sensor menggunakan Complementary Filter dengan koefisien 0,99 serta Low-Pass Filter pada data gyroscope untuk memperoleh estimasi sudut yang lebih stabil.
3. Sistem kendali PID digunakan untuk menghasilkan koreksi berdasarkan perbedaan antara sudut aktual dan titik keseimbangan robot.
4. Penyesuaian parameter kontrol dan pengaturan PWM membantu memperoleh respons motor yang sesuai untuk mempertahankan keseimbangan robot.
5. Berdasarkan pengujian lintasan, robot memperoleh jarak tempuh sebesar **[Jarak] meter** dengan waktu tempuh **[Waktu] detik** dan kecepatan rata-rata sebesar **[Kecepatan] m/s**.

### 8.2 Video Demonstrasi

Video berikut menunjukkan hasil implementasi dan pengujian Self-Balancing Robot.

<div align="center">

https://github.com/user-attachments/assets/054887f1-e76c-4418-924e-b726c09f81ea

</div>

### 8.3 Dokumentasi Proyek

<div align="center">

| Tampak Depan | Tampak Samping | Tampak Keseluruhan |
|:---:|:---:|:---:|
| <img width="180" alt="Tampak Depan Robot" src="../assets/depan.jpeg"> | <img width="180" alt="Tampak Samping Robot" src="../assets/samping.jpeg"> | <img width="180" alt="Tampak Keseluruhan Robot" src="../assets/keseluruhan.jpeg"> |

</div>

---

## Struktur Repository

```text
FP-Embed-SelfBalancingRobot-Kelompok-14/
│
├── assets/
│   ├── depan.jpeg
│   ├── diagram blok.png
│   ├── diagram power management.png
│   ├── keseluruhan.jpeg
│   └── samping.jpeg
│
├── Serial Plotter/
│   └── readme.md
│
├── src/
│   └──main.ino
│
└── test/
    ├── imu_offset_test.ino
    └──motor_pwm_test.ino
```

---

**Self-Balancing Robot Project**  
Kelompok 14 – 2026


