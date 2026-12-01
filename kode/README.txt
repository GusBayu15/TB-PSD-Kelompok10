SiPus (Sistem Peminjaman Perpustakaan Mini)
Tugas Besar Pemrograman dan Struktur Data
Kelompok 10, Kelas E
Program Studi Teknologi Informasi, Fakultas Teknik, Universitas Udayana

ANGGOTA
1. Putu Agus Bayu Krishna Nanda  (260530911136)  Mahasiswa A
2. Raditya Aryasatya             (260530911143)  Mahasiswa B

Repositori: https://github.com/GusBayu15/TB-PSD-Kelompok10


ISI FOLDER KODE
sipus.h        Konstanta, definisi struct, dan prototipe fungsi
buku.cpp       F1 kelola buku, F5 pencarian buku, F6 pengurutan buku
anggota.cpp    F2 kelola anggota
transaksi.cpp  F3 peminjaman, F4 pengembalian dan denda, F8 fungsi rekursif
laporan.cpp    F7 rekap peminjaman per kategori dan bulan
berkas.cpp     Fitur tambahan: simpan dan muat data ke berkas teks
main.cpp       Menu utama program
uji.cpp        Pengujian otomatis dengan fungsi cek()


KOMPILASI
Jalankan perintah berikut di dalam folder kode.

Program utama:
g++ -std=c++17 -Wall -o sipus main.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp

Program pengujian:
g++ -std=c++17 -Wall -o uji uji.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp


MENJALANKAN PROGRAM
Windows PowerShell (terminal VS Code):  .\sipus   lalu   .\uji
Windows Command Prompt:                 sipus     lalu   uji
Linux atau WSL:                         ./sipus   lalu   ./uji

Hasil pengujian yang benar diakhiri baris "41 lulus, 0 gagal".


MENU PROGRAM
1. Kelola Buku        Tambah, ubah, hapus, dan tampilkan buku
2. Kelola Anggota     Tambah, ubah, dan tampilkan anggota
3. Daftar Buku        Tampilkan buku, bisa diurutkan berdasarkan kode,
                      judul, atau jumlah dipinjam
4. Pinjam Buku        Mencatat peminjaman (maksimal 3 buku per anggota)
5. Kembalikan Buku    Mencatat pengembalian dan menghitung denda
6. Cari Buku          Cari potongan judul atau cari kode (binary search)
7. Laporan Bulanan    Rekap per kategori dan bulan, total denda,
                      dan riwayat transaksi anggota
0. Keluar             Menyimpan data lalu menutup program

Format kode buku  : BK-xxx, contoh BK-001
Format ID anggota : AG-xxx, contoh AG-001
Format tanggal    : hari bulan tahun, contoh 3 11 2026
                    (boleh juga 3/11/2026 atau 3-11-2026)
Lama peminjaman 7 hari, denda Rp1.000 per hari keterlambatan.


PENYIMPANAN DATA
Saat dibuka, program memuat data dari sipus_data.txt yang ada di folder
yang sama. Saat memilih 0 (Keluar), semua data disimpan kembali ke berkas
itu. Kalau berkas belum ada, program dimulai dengan data kosong.
Baris yang rusak di dalam berkas akan dilewati dan jumlahnya ditampilkan.


PENGUJIAN MEMORI (ADDRESSSANITIZER)
MinGW di Windows umumnya tidak mendukung AddressSanitizer, jadi pengujian
memori dijalankan di Linux atau WSL dari dalam folder kode:

g++ -std=c++17 -Wall -g -fsanitize=address -o uji_asan uji.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp
./uji_asan

g++ -std=c++17 -Wall -g -fsanitize=address -o sipus_asan main.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp
./sipus_asan

Program dinyatakan bersih kalau tidak muncul laporan "ERROR: AddressSanitizer"
maupun "LeakSanitizer" setelah program selesai.
Sebagai alternatif bisa memakai Valgrind: valgrind --leak-check=full ./uji
