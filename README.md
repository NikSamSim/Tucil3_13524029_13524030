# Tugas Kecil 3 IF2211 Strategi Algoritma - Ice Sliding Puzzle Solver

![Cover Ice Sliding Puzzle Solver](assets/cover.gif)

## Deskripsi

**Ice Sliding Puzzle Solver** adalah program C++ berbasis GUI untuk mencari solusi permainan papan bertema es. Pemain berada pada petak awal `Z` dan akan terus meluncur ke arah yang dipilih sampai tertahan oleh dinding `X`. Tujuan permainan adalah mencapai portal `O` setelah melewati angka target secara berurutan.

Program membaca papan, biaya setiap petak, lalu mencari rute menggunakan beberapa algoritma pencarian. Hasil pencarian ditampilkan sebagai urutan gerakan `U`, `D`, `L`, dan `R`, beserta total biaya, jumlah iterasi, waktu eksekusi, dan animasi playback solusi.

## Aturan Papan

Simbol yang digunakan pada papan:

| Simbol | Arti |
|:------:|------|
| `Z` | Posisi awal pemain, harus tepat satu |
| `O` | Tujuan akhir atau portal, harus tepat satu |
| `X` | Batu/dinding, pemain berhenti tepat sebelum petak ini |
| `L` | Lava, gerakan yang menyentuh petak ini tidak valid |
| `*` | Petak es biasa yang dapat dilalui |
| `0`-`9` | Target bernomor yang harus dilewati berurutan |

Jika papan memiliki target bernomor, gunakan urutan mulai dari `0` sampai angka terbesar yang muncul. Pemain tidak boleh melewati angka yang lebih besar sebelum angka sebelumnya terpenuhi.

## Algoritma

Program menyediakan algoritma berikut melalui GUI:

| Algoritma | Keterangan |
|-----------|------------|
| BFS | Mencari solusi berdasarkan jumlah langkah terpendek |
| UCS | Memprioritaskan jalur dengan total biaya terendah |
| GBFS | Memprioritaskan state dengan nilai heuristik terkecil |
| A* | Menggabungkan biaya aktual dan heuristik, `f(n) = g(n) + h(n)` |

Heuristik yang tersedia untuk A* dan GBFS:

| Heuristik | Keterangan |
|-----------|------------|
| Manhattan | `abs(dx) + abs(dy)` |
| Euclidean | Jarak garis lurus antara posisi dan target |
| Chebyshev | `max(abs(dx), abs(dy))` |

UCS dan BFS tidak membutuhkan pemilihan heuristik.

## Fitur

- GUI interaktif berbasis Raylib.
- Input papan secara manual melalui kolom baris, kolom, peta, dan cost.
- Upload file `.txt` melalui dialog native.
- Validasi input untuk ukuran papan, simbol, jumlah start, jumlah goal, dan matriks cost.
- Visualisasi papan dengan aset gambar dan animasi.
- Output solusi, cost, jumlah iterasi, waktu eksekusi, dan total langkah.
- Playback solusi per langkah dengan tombol maju, mundur, play/stop, reverse, dan pengatur kecepatan.
- Simpan hasil solusi ke file `.txt`, termasuk urutan papan untuk setiap langkah.

## Format Input

File input harus berformat `.txt` dengan susunan:

```text
<jumlah_baris> <jumlah_kolom>
<baris_peta_1>
<baris_peta_2>
...
<baris_peta_n>
<baris_cost_1>
<baris_cost_2>
...
<baris_cost_n>
```

Catatan:

- Tulis baris peta tanpa spasi agar koordinat target terbaca konsisten.
- Matriks cost harus memiliki ukuran yang sama dengan papan.
- Setiap nilai cost dipisahkan dengan spasi.
- Cost untuk `X` dan `L` tetap perlu ditulis agar ukuran matriks lengkap, walaupun tidak dipakai sebagai petak valid.

Contoh:

```text
7 7
XXXXXXX
X0****X
X**X**X
X****OX
X1***LX
XZ**X*X
XXXXXXX
999 999 999 999 999 999 999
999 3   5   2   8   1   999
999 7   4   999 6   9   999
999 2   8   3   5   4   999
999 6   1   7   2   999 999
999 9   3   4   999 8   999
999 999 999 999 999 999 999
```

Beberapa contoh kasus uji tersedia di folder `test/`.

## Prasyarat

Program membutuhkan:

- Compiler C++ dengan dukungan C++17.
- `make` atau `mingw32-make`.
- Raylib.

Program harus dijalankan dari root repository agar path aset dapat ditemukan.

## Cara Menjalankan

Clone repository:

```bash
git clone https://github.com/Irvin-Tandiarrang-Sumual/Tucil3_13524029_13524030.git
cd Tucil3_13524029_13524030
```

### Windows

Program membutuhkan library Raylib untuk MinGW terlebih dahulu. Buka terminal MSYS2 UCRT64 dan jalankan:

```bash
pacman -S mingw-w64-ucrt-x86_64-raylib
```

Compile program (pastikan gunakan powershell):

```bash
mingw32-make clean
mingw32-make compile
```

Jalankan program:

```bash
mingw32-make run
```

Atau compile dan jalankan langsung:

```bash
mingw32-make
```

### Linux

Install tool dasar:

```bash
sudo apt update
sudo apt install build-essential pkg-config
```

Install Raylib, build dari source:

```bash
sudo apt install -y git cmake libasound2-dev mesa-common-dev libx11-dev libxrandr-dev libxi-dev xorg-dev libgl1-mesa-dev libglu1-mesa-dev
git clone https://github.com/raysan5/raylib.git
cd raylib/src
make PLATFORM=PLATFORM_DESKTOP
sudo make install
cd ../..
```

Untuk dialog upload/simpan file di Linux, install salah satu dari `zenity`, `kdialog`, atau `yad`. Contoh:

```bash
sudo apt install zenity
```

Compile program:

```bash
make clean
make compile
```

Jalankan program:

```bash
make run
```

Atau compile dan jalankan langsung:

```bash
make
```

## Cara Menggunakan GUI

1. Masukkan jumlah baris dan kolom.
2. Masukkan peta papan pada area input peta.
3. Masukkan matriks cost pada area input cost.
4. Klik tombol **Muat Masukan** untuk memvalidasi dan menampilkan papan.
5. Pilih algoritma. Untuk A* atau GBFS, pilih heuristik terlebih dahulu.
6. Klik **Proses** untuk mencari solusi.
7. Gunakan kontrol playback untuk melihat langkah solusi.
8. Klik **Save** untuk menyimpan hasil solusi ke file `.txt`.

Sebagai alternatif, klik **Unggah TXT** untuk memuat file input dari folder `test/` (Jangan lupa untuk tetap menekan tombol **Muat Masukan**).

## Struktur Folder

```text
Tucil3_13524029_13524030/
├── assets/              # Aset gambar, tombol, angka, dan animasi GUI
├── bin/                 # Output executable hasil build
├── build/               # Object file hasil build
├── doc/                 # Dokumen
├── src/
│   ├── headers/         # Header program
│   ├── lib/             # Implementasi reader, GUI, dan algoritma
│   └── main.cpp         # Entry point program GUI
├── test/                # File input dan contoh output pengujian
├── Makefile             # Script build dan run
├── .gitignore
└── README.md
```

## Kontributor

| NIM | Nama |
|:----|:-----|
| 13524029 | Niko Samuel Simanjuntak |
| 13524030 | Irvin Tandiarrang Sumual |
