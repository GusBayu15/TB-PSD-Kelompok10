// sipus.h (definisi tipe data dan prototipe fungsi)
#ifndef SIPUS_H
#define SIPUS_H

#include <string>
using namespace std;

const int JML_KATEGORI = 5;    // Ukuran baris rekap
const int JML_BULAN = 12;      // Ukuran kolom rekap
const int MAKS_PINJAM = 3;     // Batas buku/anggota
const int DENDA_HARIAN = 1000; // Rupiah per hari
const int LAMA_PINJAM = 7;     // (T) Lama pinjam dalam hari

struct Tanggal {
    int hari, bulan, tahun;
};

struct Buku {
    string kode;       // Format "BK-001"
    string judul;
    string penulis;
    int kategori;      // 0..JML_KATEGORI-1
    int tahun;
    int stok;          // Eksemplar tersedia
    int totalDipinjam; // Untuk statistik
};

struct Anggota {
    string id;         // Format "AG-001"
    string nama;
    string prodi;
    int sedangPinjam; 
};

struct Transaksi {
    int nomor;
    string idAnggota;
    string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali; // Diisi saat buku kembali
    bool selesai;
    int denda;
};

struct DaftarBuku {
    Buku* data; int n, kapasitas;
};

struct DaftarAnggota {
    Anggota* data; int n, kapasitas;
};

struct DaftarTransaksi {
    Transaksi* data; int n, kapasitas;
};

void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool tambahBuku(DaftarBuku& d, const Buku& b);
bool hapusBuku(DaftarBuku& d, const string& kode);
Buku* cariKode(DaftarBuku& d, const string& kode);
void cariJudul(const DaftarBuku& d, const string& kata);
void urutkanKode(DaftarBuku& d);
int binarySearchKode(const Buku arr[], int kiri,
                     int kanan, const string& kode);

void perbesar(DaftarBuku& d);
bool kodeBukuValid(const string& kode);
bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& baru);
void tampilBuku(const DaftarBuku& d);
string namaKategoriBuku(int kategori);
// Tambahan kelompok (T) untuk F5 dan F6 (Milestone 4)
string hurufKecil(const string& s);
bool judulCocok(const string& judul, const string& kata);
void urutkanJudul(DaftarBuku& d);
void urutkanDipinjam(DaftarBuku& d);

bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a, const string& idAg,
                const string& kodeBk, const Tanggal& tgl);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                    DaftarAnggota& a, int nomor,
                    const Tanggal& tgl);
int selisihHari(const Tanggal& awal,
                const Tanggal& akhir);
int totalDendaRekursif(const Transaksi arr[], int n);

void inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void bebaskan(DaftarAnggota& d);
void perbesar(DaftarAnggota& d);
bool idAnggotaValid(const string& id);
bool tambahAnggota(DaftarAnggota& d, const Anggota& a);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
bool ubahAnggota(DaftarAnggota& d, const string& id, const Anggota& baru);
void tampilAnggota(const DaftarAnggota& d);
void inisialisasi(DaftarTransaksi& t, int kapasitasAwal);
void bebaskan(DaftarTransaksi& t);
bool masihDipinjam(const DaftarTransaksi& t, const string& kodeBk);

void perbesar(DaftarTransaksi& t);
bool tanggalValid(const Tanggal& tgl);
Tanggal tambahHari(const Tanggal& tgl, int jumlahHari);
void hitungDenda(const Tanggal& pinjam, const Tanggal& kembali,
                 int& hariTelat, int& denda);
Transaksi* cariTransaksi(DaftarTransaksi& t, int nomor);
void tampilTransaksiAktif(const DaftarTransaksi& t);
int riwayatRekursif(const Transaksi arr[], int n, const string& idAg);

void isiRekap(const DaftarTransaksi& t,
              const DaftarBuku& b, int rekap[][JML_BULAN]);
void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[]);

// Tambahan kelompok (T) untuk fitur tambahan penyimpanan berkas
bool simpanData(const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t, const string& namaBerkas);
bool muatData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
              const string& namaBerkas, int& barisRusak);

#endif
