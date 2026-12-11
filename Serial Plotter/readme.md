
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
| Kemampuan balancing | [Target durasi] |
| Jarak tempuh | [Target jarak] meter |
| Kecepatan maju | [Target kecepatan] m/s |
| Kondisi robot | Tidak jatuh selama pengujian |
| Permukaan lintasan | [Jenis permukaan] |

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

Sensor IMU digunakan untuk memperoleh informasi orientasi dan pergerakan robot melalui accelerometer dan gyroscope.

**Accelerometer:**
- Mengukur percepatan pada sumbu X, Y, dan Z.
- Digunakan untuk memperkirakan sudut kemiringan robot.
- Memiliki kelemahan berupa noise akibat getaran dan percepatan gerak.

**Gyroscope:**
- Mengukur kecepatan sudut pada sumbu X, Y, dan Z.
- Digunakan untuk memperkirakan perubahan sudut berdasarkan integrasi kecepatan sudut.
- Memiliki kelemahan berupa drift akibat akumulasi kesalahan pembacaan.

#### Metode Filtering

Metode filtering yang digunakan adalah [Complementary Filter / Kalman Filter / Metode lainnya].

**Rumus Complementary Filter:**

```text
Angle = α × (Angle_prev + Gyro × dt)
      + (1 - α) × AccelAngle
```

Keterangan:

- `Angle` : Sudut hasil filtering.
- `α` : Koefisien filtering.
- `Angle_prev` : Sudut hasil perhitungan sebelumnya.
- `Gyro` : Kecepatan sudut dari gyroscope.
- `dt` : Interval waktu pembacaan sensor.
- `AccelAngle` : Sudut berdasarkan accelerometer.

**Parameter Filtering:**

<div align="center">

| Parameter | Nilai |
|---|---|
| Metode filtering | [Metode] |
| Koefisien α | [Nilai] |
| Sampling time | [Nilai] ms |
| Sensor IMU | [Tipe sensor] |

</div>

### 5.2 Sistem Kontrol

Sistem kendali digunakan untuk mempertahankan posisi robot agar tetap tegak dengan mengatur kecepatan putaran kedua motor.

Metode kontrol yang digunakan adalah **[PID / PD / LQR / Metode lainnya]**.

#### Algoritma PID

Persamaan dasar PID:

```text
Error = Setpoint - ActualAngle

Output = Kp × Error
       + Ki × Integral(Error)
       + Kd × Derivative(Error)
```

Keterangan:

- `Kp` : Konstanta Proportional.
- `Ki` : Konstanta Integral.
- `Kd` : Konstanta Derivative.
- `Error` : Selisih sudut target dan sudut aktual.
- `Output` : Sinyal kendali motor.

#### Parameter Kontrol Akhir

<div align="center">

| Parameter | Nilai |
|---|---:|
| Kp | [Nilai] |
| Ki | [Nilai] |
| Kd | [Nilai] |
| Setpoint sudut | [Nilai]° |
| Output PWM minimum | [Nilai] |
| Output PWM maksimum | [Nilai] |
| Sampling time | [Nilai] ms |

</div>

#### Proses Tuning

Proses tuning dilakukan melalui beberapa tahapan:

1. Menentukan nilai awal parameter kontrol.
2. Menguji respons robot ketika mengalami kemiringan.
3. Menyesuaikan nilai Kp untuk memperoleh respons koreksi.
4. Menyesuaikan nilai Kd untuk mengurangi osilasi.
5. Menyesuaikan nilai Ki jika terdapat error steady-state yang perlu dikoreksi.
6. Melakukan pengujian berulang hingga diperoleh keseimbangan yang stabil.

---

## 6. Hasil Pengujian dan Data Eksperimen

### 6.1 Pengujian Sensor dan Filtering

Pengujian dilakukan untuk membandingkan pembacaan sudut dari accelerometer (raw) dengan hasil filtering.

<div align="center">

<!-- ================================================= -->
<!-- 📷 INPUT GAMBAR DI SINI: Grafik Raw vs Filtered   -->
<!-- Ganti path gambar di bawah ini                    -->
<!-- ================================================= -->

![Grafik Raw vs Filtered](docs/images/angle-filtering.png)

</div>

**Analisis Grafik:**

[Jelaskan perbedaan pembacaan sudut raw dan filtered, tingkat noise, kestabilan pembacaan, serta pengaruh filtering terhadap sistem.]

### 6.2 Pengujian Respons Keseimbangan

<div align="center">

<!-- ================================================= -->
<!-- 📷 INPUT GAMBAR DI SINI: Grafik Respons Sudut    -->
<!-- Ganti path gambar di bawah ini                   -->
<!-- ================================================= -->

![Grafik Respons Sudut](docs/images/balancing-response.png)

</div>

**Analisis Grafik:**

[Jelaskan respons robot ketika mempertahankan keseimbangan, besarnya osilasi sudut, waktu pemulihan, dan kestabilan terhadap setpoint.]

### 6.3 Pengujian Performa Lintasan

Pengujian dilakukan untuk mengetahui kemampuan robot dalam mempertahankan keseimbangan ketika bergerak maju.

<div align="center">

| Percobaan | Jarak Tempuh (m) | Waktu (s) | Kecepatan (m/s) | Status |
|:---:|---:|---:|---:|---|
| 1 | [Jarak] | [Waktu] | [Kecepatan] | [Berhasil/Jatuh] |
| 2 | [Jarak] | [Waktu] | [Kecepatan] | [Berhasil/Jatuh] |
| 3 | [Jarak] | [Waktu] | [Kecepatan] | [Berhasil/Jatuh] |
| 4 | [Jarak] | [Waktu] | [Kecepatan] | [Berhasil/Jatuh] |
| 5 | [Jarak] | [Waktu] | [Kecepatan] | [Berhasil/Jatuh] |

</div>

**Perhitungan Kecepatan:**

```text
Kecepatan = Jarak Tempuh / Waktu Tempuh
```

**Ringkasan Hasil Pengujian:**

<div align="center">

| Parameter | Hasil |
|---|---|
| Total percobaan | [Jumlah] |
| Percobaan berhasil | [Jumlah] |
| Percobaan gagal | [Jumlah] |
| Jarak terbaik | [Nilai] meter |
| Waktu terbaik | [Nilai] detik |
| Kecepatan rata-rata | [Nilai] m/s |
| Persentase keberhasilan | [Nilai] % |

</div>

---

## 7. Analisis Kendala dan Evaluasi

Selama proses perancangan, perakitan, dan pengujian, terdapat beberapa kendala teknis yang ditemukan.

<div align="center">

| No. | Kendala | Penyebab | Solusi yang Diterapkan |
|:---:|---|---|---|
| 1 | Deadzone motor | Motor tidak merespons PWM rendah | [Solusi] |
| 2 | Getaran pada IMU | Getaran mekanis dari motor dan rangka | [Solusi] |
| 3 | Titik berat terlalu tinggi | Distribusi massa komponen kurang optimal | [Solusi] |
| 4 | Penurunan tegangan baterai | Beban motor menyebabkan voltage drop | [Solusi] |
| 5 | Robot mengalami osilasi | Parameter kontrol belum optimal | [Solusi] |
| 6 | [Kendala lainnya] | [Penyebab] | [Solusi] |

</div>

### 7.1 Evaluasi Mekanis

[Jelaskan evaluasi struktur sasis, posisi baterai, posisi sensor IMU, distribusi berat, pemasangan motor, dan roda.]

### 7.2 Evaluasi Elektronik

[Jelaskan evaluasi sistem kelistrikan, kestabilan tegangan, wiring, motor driver, dan pembacaan sensor.]

### 7.3 Evaluasi Software

[Jelaskan evaluasi algoritma filtering, parameter kontrol, sampling time, dan respons sistem.]

---

## 8. Kesimpulan dan Video Demonstrasi

### 8.1 Kesimpulan

Berdasarkan proses perancangan, implementasi, dan pengujian yang telah dilakukan, dapat disimpulkan bahwa:

1. [Kesimpulan mengenai keberhasilan perancangan hardware.]
2. [Kesimpulan mengenai implementasi sensor IMU dan filtering.]
3. [Kesimpulan mengenai performa sistem kontrol.]
4. [Kesimpulan mengenai kemampuan robot mempertahankan keseimbangan.]
5. [Kesimpulan mengenai hasil pengujian jarak dan kecepatan.]

### 8.2 Video Demonstrasi

Video berikut menunjukkan hasil implementasi dan pengujian Self-Balancing Robot.

**Link Video Demonstrasi:** [Masukkan Link Google Drive / YouTube]

<div align="center">

<!-- ==================================================== -->
<!-- 📷 INPUT GAMBAR DI SINI: Thumbnail Video Demonstrasi -->
<!-- Ganti path gambar dan LINK_VIDEO di bawah ini        -->
<!-- ==================================================== -->

[![Video Demonstrasi](docs/images/video-thumbnail.png)](LINK_VIDEO)

</div>

### 8.3 Dokumentasi Proyek

<div align="center">

| Tampak Depan | Tampak Samping | Tampak Keseluruhan |
|:---:|:---:|:---:|
| <img width="180" alt="Tampak Depan Robot" src="https://github.com/user-attachments/assets/aa05437c-0154-4386-8723-b2f11892c452"> | <img width="180" alt="Tampak Samping Robot" src="https://github.com/user-attachments/assets/0d24aedf-d710-4935-bab2-445304ea0086"> | <img width="180" alt="Tampak Keseluruhan Robot" src="https://github.com/user-attachments/assets/e8f05a5d-9238-45a8-a174-92668addba83"> |

</div>


---

## Struktur Repository

```text
FP-Embed-SelfBalancingRobot-Kelompok-14/
│
├── readme.md                      # Dokumentasi utama proyek
│
├── Serial Plotter/
│   └── readme.md                  # Laporan Final Proyek (dokumen ini)
│
├── src/                           # Kode program (firmware)
│
├── assets/                        # Aset pendukung (gambar, dll.)
│
└── test/                          # File pengujian
```

---

**Self-Balancing Robot Project**  
[ Nama Kelompok ] – [ Tahun ]
