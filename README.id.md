<div align="center">

# Quotamon

**Sisa kuota langganan AI, di layar kecil di meja.**

Codex · Cursor · Copilot · Claude · Grok<br>
Monitor 7 inci dengan teman piksel dan batang sisa kuota

[![Build](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml)
[![ESP32-S3](https://img.shields.io/badge/ESP32--S3-800%C3%97480-70e4bf?labelColor=111e2a)](firmware)
[![LVGL](https://img.shields.io/badge/LVGL-8.4-65bbff?labelColor=111e2a)](native)
[![BLE](https://img.shields.io/badge/Orca-BLE-bca3ff?labelColor=111e2a)](orca-integration)
[![License](https://img.shields.io/badge/License-MIT-91a6b8?labelColor=111e2a)](LICENSE)

<details>
<summary><strong>Bahasa Indonesia</strong> · 16</summary>

[English](README.md) · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · [日本語](README.ja.md) · [Deutsch](README.de.md) · [हिन्दी](README.hi.md) · [Español](README.es.md) · [العربية](README.ar.md)<br>
[Français](README.fr.md) · [বাংলা](README.bn.md) · [Português](README.pt.md) · **Bahasa Indonesia** · [اردو](README.ur.md) · [Русский](README.ru.md) · [Naijá](README.pcm.md) · [العربية المصرية](README.ar-EG.md)

</details>

[Buka dalam bahasa peramban](https://cdn.jsdelivr.net/gh/guyster323/ESP32_7inch_Quotamon@main/assets/readme/language.html) · [Mulai cepat](#quick-start) · [Yang baru](#whats-new) · [Perubahan](#changelog) · [Portabel](docs/PORTABLE_BRIDGE.md) · [Firmware](docs/UPLOAD.md) · [Arsitektur](docs/ARCHITECTURE.md)

<a href="assets/readme/id/quotamon-demo.mp4">
  <img src="assets/readme/id/quotamon-demo.gif" width="1000" alt="Quotamon · Bahasa Indonesia">
</a>

<sub><a href="assets/readme/id/quotamon-demo.mp4">Buka MP4</a> · <a href="assets/readme/id/quotamon-display.png">Gambar diam</a></sub>

</div>

Gambar dan gerak memakai **kode LVGL yang sama dengan papan**. Angka hanya contoh. Bingkai, sentuhan, layar mati, dan layar nyala adalah simulasi, bukan foto perangkat.

## Lihat ringkasan dulu, detail saat disentuh

| Lima akun sekaligus | Waktu sampai reset | Ketahui seberapa baru data |
|---|---|---|
| Tiga akun Codex bersama Cursor dan Copilot. Sampai 20 akun berhalaman. | Jadwal 5 jam dan mingguan tampil bersama. Cursor memakai satu reset bersama. | Waktu penyegaran layar dan waktu pengumpulan sumber dipisah. |

| Karakter menyampaikan status | Detail dengan sentuhan | Orca yang sudah ada tetap dipakai |
|---|---|---|
| Normal, hati-hati, kritis, habis, offline, dan informasi lama. | Setiap batas, pilihan akun, dan pengaturan tampilan. | Aplikasi portabel Windows mengirim data lewat BLE. |

## Yang terbaca di layar

[![Beranda Bahasa Indonesia](visuals/locales/lcd-id-home.png)](visuals/locales/lcd-id-home.png)

Di halaman utama Codex dan dasbor web, `Reset Tickets n ea` menunjukkan jumlah tiket. Dua tiket yang paling cepat kedaluwarsa tampil sebagai `Ticket1` dan `Next`. Gulir daftar detail pada LCD untuk melihat sisa hari, jam, dan menit setiap tiket. Bilah `5H`, `W`, dan `M` menunjukkan sisa waktu untuk reset lima jam, mingguan, atau bulanan.

## Cara terhubung

```mermaid
flowchart LR
    A["Orca yang ada"] --> B["Quotamon portabel"]
    B <-->|BLE| C["Layar sentuh ESP32-S3"]
    D["Ponsel terdaftar"] <-->|BLE| C
```

ESP32 menggambar dan menerima sentuhan. PC di dekatnya yang menjalankan Orca dan jembatan portabel mengirim data langganan. Wi-Fi dan masuk lewat layar tidak diperlukan. Pengiriman setiap **60 detik**, detak setiap **10 detik**. Putus atau **35 detik** tanpa lalu lintas yang sah menghapus tampilan.

## Mulai cepat

1. **Siapkan papan.** Targetnya **Waveshare ESP32-S3-Touch-LCD-7 Rev1.2, 800×480**. [Firmware](docs/UPLOAD.md).
2. **Jalankan aplikasi portabel.** Unduh `Quotamon-Portable-win-x64-preview` dari [build Windows](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml) yang berhasil, ekstrak seluruh ZIP, lalu jalankan **Quotamon.exe**.
3. **Pilih akun.** Buka Orca, lalu simpan akun, alias, paket, dan urutan.
4. **Hubungkan lewat BLE.** Mulai pemasangan di perangkat, cari layar di PC, dan setujui angka 6 digit yang sama di kedua sisi.

Perlu Windows 10 2004 atau lebih baru / Windows 11, x64, dan Bluetooth LE. Simpan seluruh folder. Jika gagal sebelum angka muncul, lihat [pemulihan Windows](docs/PORTABLE_BRIDGE.md).

## Bahasa dan jadwal layar mati

Di **layar pertama** web portabel atau ESP32, memilih satu dari 16 bahasa langsung disimpan. Bisa juga lewat **Pengaturan → Bahasa → Simpan**. **Pengaturan → Jadwal layar mati** hanya mematikan lampu latar menurut waktu lokal PC. BLE tetap menerima data. Menyentuh layar yang mati menyalakannya selama **5 menit**. Di ESP32, sentuh waktu lalu masukkan 4 angka: `0730` menjadi `07:30`. [Panduan](docs/LANGUAGES_AND_SCREEN_SCHEDULE.md)

## Mengontrol layar dengan ponsel yang dipasangkan

Papan memasangkan **satu PC dan satu ponsel** secara terpisah. PC mengirim pemakaian, sambungan ponsel yang terautentikasi dipakai untuk mengetahui kehadiran. Di LCD buka **Sambungan BLE → Kehadiran ponsel → Daftarkan ponsel**, pilih Quotamon di Bluetooth ponsel, lalu setujui angka yang sama.

- **60 detik** setelah ponsel terdaftar terputus, layar mati dan menyala lagi saat tersambung otomatis dan terautentikasi.
- Jadwal lebih diutamakan daripada kehadiran. Sentuhan menyalakan layar 5 menit dengan kecerahan tersimpan.
- Tidak memakai aplikasi tambahan, pemindaian iklan, pencocokan nama, atau Wi-Fi. Ponsel tidak dapat membaca data akun.
- Sambungan ulang yang diuji memakai HID kendali konsumen, tanpa keyboard, tetikus, atau masukan otomatis.

## Teman piksel

Mereka berkedip, bernapas, dan mengubah gerak sesuai sisa kuota serta keadaan sumber. Beberapa akun layanan yang sama bergerak pada waktu berbeda.

| Layanan | Data | Akun |
|---|---|---|
| Codex | Batas 5 jam dan mingguan Orca serta kedaluwarsa kredit reset | Bawaan + akun kelolaan |
| Claude | Batas mingguan dan model tambahan Orca | Bawaan + akun kelolaan |
| Cursor | Cursor Models · Other Models | Akun aktif |
| Grok | Kelompok kuota yang disediakan Orca | Akun aktif |
| Copilot | SDK kuota CLI Copilot Windows, lewat npm global atau jalur GitHub Copilot CLI | Akun CLI saat ini · percobaan |

<a name="whats-new"></a>

## Yang baru

### 2026-12-03 — Jumlah tiket, daftar kedaluwarsa, dan bilah reset

Halaman utama dan dasbor web menampilkan jumlah tiket reset Codex dan dua tiket yang paling cepat kedaluwarsa. Buka kartu Codex pada LCD untuk menggulir daftar lengkap. Bilah 5H, W, dan M menunjukkan waktu yang tersisa sebelum reset. Tangkapan layar, GIF, dan MP4 diperbarui dalam 16 bahasa.

[Jumlah tiket, daftar kedaluwarsa, dan bilah reset](docs/UI_CONSISTENCY.md) · [MP4](assets/readme/id/quotamon-demo.mp4) · [PNG](assets/readme/id/quotamon-display.png)

<a name="changelog"></a>

## Perubahan

- **2026-12-03:** Pembaruan menampilkan jumlah tiket reset Codex, daftar kedaluwarsa yang bisa digulir di LCD, dan bilah reset paket. README, tangkapan layar, GIF, dan MP4 diperbarui dalam 16 bahasa.
- **2026-11-18:** tombol beranda lebih rapat dan 16 bahasa disimpan dari layar pertama.
- **2026-11-17:** kredit reset Codex, warna paket, dan pengenalan CLI Copilot Windows.
- **2026-10-20:** sambungan terautentikasi PC dan ponsel dipisah untuk mengontrol layar.
- **2026-10-16:** lima bahasa, layar mati harian, dan animasi karakter.
- Entri yang lebih lama ada di [README bahasa Inggris](README.md#changelog).

## Pengembangan dan dokumen

| | |
|---|---|
| [Portable](docs/PORTABLE_BRIDGE.md) | [Architecture](docs/ARCHITECTURE.md) |
| [Firmware](docs/UPLOAD.md) | [BLE](docs/BLE_PROTOCOL.md) |

## Kredit

Seni piksel dan batang persen berasal dari [F108pro Usage Monitor](https://github.com/guyster323/F108pro_Usage_monitor). Robot ungu Copilot adalah ilustrasi baru proyek ini. Kode: [MIT](LICENSE). Lisensi pihak ketiga: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

