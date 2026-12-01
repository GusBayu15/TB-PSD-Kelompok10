#include <iostream>
#include "sipus.h"
using namespace std;

void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}


void perbesar(DaftarBuku& d) {
    int kapasitasBaru = d.kapasitas * 2;
    Buku* baru = new Buku[kapasitasBaru];
    for (int i = 0; i < d.n; i++) {
        baru[i] = d.data[i];      
    }
    delete[] d.data;               
    d.data = baru;
    d.kapasitas = kapasitasBaru;
}

bool kodeBukuValid(const string& kode) {
    if (kode.length() != 6) return false;
    if (kode.substr(0, 3) != "BK-") return false;
    for (int i = 3; i < 6; i++) {
        if (kode[i] < '0' || kode[i] > '9') return false;
    }
    return true;
}

Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) return &d.data[i];
    }
    return nullptr;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!kodeBukuValid(b.kode)) return false;
    if (cariKode(d, b.kode) != nullptr) return false;   
    if (b.kategori < 0 || b.kategori >= JML_KATEGORI) return false;
    if (b.stok < 0) return false;
    if (d.n == d.kapasitas) perbesar(d);
    d.data[d.n] = b;
    d.n++;
    return true;
}

bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& baru) {
    Buku* p = cariKode(d, kode);
    if (p == nullptr) return false;
    if (baru.kategori < 0 || baru.kategori >= JML_KATEGORI) return false;
    if (baru.stok < 0) return false;
    p->judul = baru.judul;
    p->penulis = baru.penulis;
    p->kategori = baru.kategori;
    p->tahun = baru.tahun;
    p->stok = baru.stok;
    return true;
}

bool hapusBuku(DaftarBuku& d, const string& kode) {
    int posisi = -1;
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) { posisi = i; break; }
    }
    if (posisi == -1) return false;
    for (int i = posisi; i < d.n - 1; i++) {
        d.data[i] = d.data[i + 1];
    }
    d.n--;
    return true;
}

string namaKategoriBuku(int kategori) {
    const string nama[JML_KATEGORI] = {"Pemrograman", "Basis Data",
                                       "Jaringan", "Matematika", "Umum"};
    if (kategori < 0 || kategori >= JML_KATEGORI) return "-";
    return nama[kategori];
}

static string kolom(const string& s, int lebar) {
    if ((int)s.length() >= lebar) return s.substr(0, lebar - 1) + " ";
    return s + string(lebar - s.length(), ' ');
}

static const string GARIS(80, '-');

static void cetakKepala() {
    cout << GARIS << "\n"
         << kolom("Kode", 8) << kolom("Judul", 26) << kolom("Penulis", 15)
         << kolom("Kategori", 12) << kolom("Tahun", 6) << kolom("Stok", 5)
         << "Dipinjam" << "\n" << GARIS << "\n";
}

static void cetakBaris(const Buku& b) {
    cout << kolom(b.kode, 8) << kolom(b.judul, 26)
         << kolom(b.penulis, 15)
         << kolom(namaKategoriBuku(b.kategori), 12)
         << kolom(to_string(b.tahun), 6)
         << kolom(to_string(b.stok), 5)
         << b.totalDipinjam << "\n";
}

void tampilBuku(const DaftarBuku& d) {
    if (d.n == 0) {
        cout << ">> Belum ada data buku.\n";
        return;
    }
    cetakKepala();
    for (int i = 0; i < d.n; i++) {
        cetakBaris(d.data[i]);
    }
    cout << GARIS << "\n"
         << "Jumlah buku: " << d.n
         << " | Kapasitas array: " << d.kapasitas << "\n";
}

// F5: huruf A-Z diubah menjadi a-z, karakter lain dibiarkan
string hurufKecil(const string& s) {
    string hasil = s;
    for (int i = 0; i < (int)hasil.length(); i++) {
        if (hasil[i] >= 'A' && hasil[i] <= 'Z') {
            hasil[i] = hasil[i] - 'A' + 'a';
        }
    }
    return hasil;
}

// F5: true kalau kata ada di dalam judul (huruf besar/kecil diabaikan)
bool judulCocok(const string& judul, const string& kata) {
    if (kata == "") return false;
    return hurufKecil(judul).find(hurufKecil(kata)) != string::npos;
}

// F5: menampilkan semua buku yang judulnya memuat kata tertentu
void cariJudul(const DaftarBuku& d, const string& kata) {
    int ketemu = 0;
    for (int i = 0; i < d.n; i++) {
        if (judulCocok(d.data[i].judul, kata)) {
            if (ketemu == 0) cetakKepala();
            cetakBaris(d.data[i]);
            ketemu++;
        }
    }
    if (ketemu == 0) {
        cout << ">> Tidak ada judul yang memuat \"" << kata << "\".\n";
    } else {
        cout << GARIS << "\n" << "Ditemukan " << ketemu << " buku.\n";
    }
}

// F5: binary search rekursif, arr harus sudah urut berdasarkan kode.
// Hasilnya indeks buku, atau -1 kalau kode tidak ada.
int binarySearchKode(const Buku arr[], int kiri,
                     int kanan, const string& kode) {
    if (kiri > kanan) return -1;                    // kasus dasar: habis
    int tengah = (kiri + kanan) / 2;
    if (arr[tengah].kode == kode) return tengah;    // kasus dasar: ketemu
    if (kode < arr[tengah].kode) {
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    }
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

// F6: true kalau buku a harus berada sebelum buku b.
// kriteria 0 = kode, 1 = judul, 2 = jumlah dipinjam (terbanyak dulu).
// Kalau nilainya sama, urutan ditentukan oleh kode.
static bool lebihDulu(const Buku& a, const Buku& b, int kriteria) {
    if (kriteria == 1) {
        string ja = hurufKecil(a.judul), jb = hurufKecil(b.judul);
        if (ja != jb) return ja < jb;
    } else if (kriteria == 2) {
        if (a.totalDipinjam != b.totalDipinjam) {
            return a.totalDipinjam > b.totalDipinjam;
        }
    }
    return a.kode < b.kode;
}

// F6: selection sort manual, record buku ditukar utuh
static void urutkan(DaftarBuku& d, int kriteria) {
    for (int i = 0; i < d.n - 1; i++) {
        int pilih = i;
        for (int j = i + 1; j < d.n; j++) {
            if (lebihDulu(d.data[j], d.data[pilih], kriteria)) pilih = j;
        }
        if (pilih != i) {
            Buku sementara = d.data[i];
            d.data[i] = d.data[pilih];
            d.data[pilih] = sementara;
        }
    }
}

void urutkanKode(DaftarBuku& d) { urutkan(d, 0); }
void urutkanJudul(DaftarBuku& d) { urutkan(d, 1); }
void urutkanDipinjam(DaftarBuku& d) { urutkan(d, 2); }
