# Sistem Pengurutan Hasil Seleksi Mahasiswa (C++)

Proyek UAS Individu — Algoritma Pemrograman, Program Studi Informatika,
Universitas Hindu Negeri I Gusti Bagus Sugriwa Denpasar.

- **Nama:** Gde Bagus Tegar Arifnata
- **NIM:** 2615231029
- **Kelas:** Informatika (IF2026B)

## Tujuan

Program membantu panitia seleksi mengolah daftar peserta dan nilai tesnya:

1. Mengurutkan peserta dari nilai tertinggi ke terendah dengan **Selection Sort**.
2. Menampilkan peringkat dan status kelulusan (**LULUS** jika nilai ≥ 75, selain itu **TIDAK LULUS**).
3. Mencari satu peserta berdasarkan nama dengan **Linear Search**.

Batas 75 hanya ketentuan contoh untuk proyek ini, bukan aturan resmi penerimaan.

## Batasan

- Jumlah peserta 1 sampai 10 (data disimpan dalam array, tanpa file atau database).
- Nilai berupa bilangan bulat 0 sampai 100.
- Nama satu kata (tanpa spasi), tidak kosong. Pencarian nama membedakan huruf besar dan kecil (`Eka` ≠ `eka`).

## Alur Program

1. `inputData()` membaca jumlah peserta, nama, dan nilai; input yang salah diminta ulang.
2. `selectionSortMenurun()` mengurutkan data dari nilai tertinggi.
3. `tampilHasil()` menampilkan peringkat, nama, nilai, dan status (memanggil `tentukanStatus()`).
4. `cariPeserta()` mencari nama dengan Linear Search; hasilnya peringkat dan nilai, atau "Peserta tidak ditemukan".

Fungsi inti: `selectionSortMenurun()`, `tentukanStatus()`, `cariPeserta()`.
Fungsi bantu: `inputData()`, `tampilHasil()`.

## Cara Kompilasi dan Menjalankan

Butuh kompiler C++ (g++ atau Dev-C++). Kode tidak memakai fitur C++11, jadi tetap bisa
dikompilasi di Dev-C++ dengan TDM-GCC 4.9.2 tanpa mengubah pengaturan.

Di Dev-C++: buka `seleksi_mahasiswa.cpp`, tekan **F11** (Compile & Run).

```bash
g++ -std=c++11 -Wall -Wextra -o seleksi seleksi_mahasiswa.cpp
./seleksi          # Windows: seleksi.exe
```

Menjalankan semua kasus uji otomatis (butuh Python 3):

```bash
python3 tests/run_tests.py ./seleksi hasil_uji.json
```

## Contoh Input dan Output

Input (yang diketik pengguna):

```
Jumlah peserta (1-10): 5
Nama peserta ke-1 (satu kata): Andi     Nilai Andi (0-100): 85
Nama peserta ke-2 (satu kata): Budi     Nilai Budi (0-100): 70
Nama peserta ke-3 (satu kata): Citra    Nilai Citra (0-100): 95
Nama peserta ke-4 (satu kata): Dika     Nilai Dika (0-100): 65
Nama peserta ke-5 (satu kata): Eka      Nilai Eka (0-100): 80
Nama yang dicari: Eka
```

Output:

```
Peringkat | Nama | Nilai | Status
1 | Citra | 95 | LULUS
2 | Andi | 85 | LULUS
3 | Eka | 80 | LULUS
4 | Budi | 70 | TIDAK LULUS
5 | Dika | 65 | TIDAK LULUS

Eka berada di peringkat 3 dengan nilai 80
```

Contoh input salah: jumlah peserta `0` menampilkan `Jumlah peserta harus 1 sampai 10`;
nilai `110`, `abc`, atau `85.5` menampilkan `Nilai tidak valid`; nama yang tidak ada
menampilkan `Peserta tidak ditemukan`.

## Isi Repositori

| Berkas | Keterangan |
|---|---|
| `seleksi_mahasiswa.cpp` | Kode sumber C++ |
| `README.md` | Petunjuk ini |
| `tests/run_tests.py` | Skrip uji otomatis 8 kasus |
| `flowchart/` | 7 flowchart + arsip UTS (lihat daftar di bawah) |
| `Laporan_UAS_Algoritma_Pemrograman.pdf` | Laporan (PDF, untuk dikumpulkan) |
| `Laporan_UAS_Algoritma_Pemrograman.docx` | Laporan versi Word (bisa diedit) |
| `Presentasi_UAS_Algoritma_Pemrograman.pptx` | Slide presentasi |

## Sumber Kode dan Penggunaan AI

Algoritma dan pseudocode berasal dari rancangan UTS penulis (Selection Sort dan Linear Search
sesuai materi kuliah Algoritma Pemrograman). Bantuan AI (Claude, Anthropic) dipakai untuk
menuliskan kode C++ dari pseudocode UTS, merapikan skrip uji, README, laporan, dan slide.
Pemeriksaan hasil: kode dikompilasi dengan `-Wall -Wextra` tanpa peringatan, lalu 8 kasus uji
dijalankan dan dibandingkan dengan simulasi manual UTS. Kasus yang gagal pada versi pertama
dicatat dan diperbaiki (lihat bagian "Perubahan dari UTS" di laporan).

## Daftar Flowchart (folder `flowchart/`)

| No | File | Isi |
|---|---|---|
| 01 | `01_Flowchart_Program_Utama.png` | Alur `main()` |
| 02 | `02_Flowchart_Fungsi_selectionSortMenurun.png` | Fungsi inti 1: Selection Sort menurun |
| 03 | `03_Flowchart_Fungsi_tentukanStatus.png` | Fungsi inti 2: status LULUS / TIDAK LULUS |
| 04 | `04_Flowchart_Fungsi_cariPeserta.png` | Fungsi inti 3: Linear Search nama |
| 05 | `05_Flowchart_Simulasi_1_Normal.png` | Simulasi kasus normal (U1) |
| 06 | `06_Flowchart_Simulasi_2_Batas.png` | Simulasi kasus batas (U2) |
| 07 | `07_Flowchart_Simulasi_3_Khusus.png` | Simulasi kasus khusus (U3) |

Folder `flowchart/arsip_UTS/` berisi flowchart asli UTS (normal berurutan A-B-C dan gagal) yang juga ada di lampiran laporan.
