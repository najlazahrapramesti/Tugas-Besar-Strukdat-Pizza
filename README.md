# Good Pizza, Great Pizza (POV Kasir)

Tugas Besar Struktur Data – S1 Sains Data, Telkom University (2026/2027)

## Deskripsi Proyek

Program console C++ yang mereplikasi mekanik **pelayanan pesanan pizza** dari game *Good Pizza, Great Pizza*. Kasir mencatat pesanan pelanggan ke antrean, lalu pemain meracik pizza, memanggangnya sesuai tingkat kematangan, memotong, dan mengemasnya. Setiap pesanan dinilai dengan skor dan rating bintang, lalu dirangkum dalam laporan recap harian.

## Fitur

- Pencatatan pesanan oleh kasir: jumlah pelanggan, nama, menu, kematangan (Matang/Krispy), dan jumlah potongan
- Buku resep yang bisa dibuka maju/mundur (Next/Prev)
- Tambah topping ke pizza dari rak bahan
- Undo topping terakhir
- Lihat kondisi pizza
- Oven dengan animasi loading bar (Matang atau Krispy)
- Potong pizza (4/6/8) dan ambil box dari tumpukan teratas (isi ulang otomatis saat habis)
- Penilaian: kematangan sesuai +30, potongan sesuai +20, ada Saus Tomat dan Keju Mozzarella +20, ada topping utama menu +30; setiap bahan salah atau dobel -15. Jika pesanan kurang sesuai, program menampilkan alasannya
- Rating bintang 1–5 dan laporan recap harian (rata-rata rating dan total pemasukan)

## Struktur Data

| Struktur Data | Jenis | Digunakan untuk |
| --- | --- | --- |
| Single Linked List | Linier | Rak bahan |
| Double Linked List | Linier | Buku resep dan recap harian |
| Multi Linked List | Nonlinier | Pizza (parent) → daftar topping (child) |
| Queue | Linier | Antrean pelanggan (FIFO) |
| Stack | Linier | Riwayat undo topping dan tumpukan box (LIFO) |

## Struktur File

- `tubes.h` – definisi struct dan prototype fungsi/prosedur
- `tubes.cpp` – implementasi semua fungsi/prosedur
- `main.cpp` – program utama (POV Kasir)

## Cara Menjalankan

Butuh compiler C++ (g++ / MinGW, atau Code::Blocks).

```bash
g++ main.cpp tubes.cpp -o pizza
./pizza
```

Di Code::Blocks: buka project, pastikan ketiga file masuk ke project, lalu Build and Run (F9).

## Anggota Kelompok

| Nama | NIM |
| --- | --- |
| Firra Rahmania Azhar | 103052500044 |
| Najla Zahra Pramesti | 103052500052 |
| Fathimah Azzahra | 103052530004 |

Dosen Pengampu: Fauzan Ramadhan
