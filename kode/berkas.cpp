// berkas.cpp: fitur tambahan, menyimpan dan memuat data dengan <fstream>
// Format berkas: tiap bagian diawali #BUKU, #ANGGOTA, atau #TRANSAKSI,
// lalu satu record per baris dengan pemisah '|'.
#include <iostream>
#include <fstream>
#include "sipus.h"
using namespace std;

// Tanda '|' dipakai sebagai pemisah, jadi diganti '/' kalau ada di teks
static string aman(const string& s) {
    string hasil = s;
    for (int i = 0; i < (int)hasil.length(); i++) {
        if (hasil[i] == '|') hasil[i] = '/';
    }
    return hasil;
}

bool simpanData(const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t, const string& namaBerkas) {
    ofstream f(namaBerkas);
    if (!f) return false;

    f << "#BUKU\n";
    for (int i = 0; i < b.n; i++) {
        const Buku& x = b.data[i];
        f << x.kode << "|" << aman(x.judul) << "|" << aman(x.penulis)
          << "|" << x.kategori << "|" << x.tahun << "|" << x.stok
          << "|" << x.totalDipinjam << "\n";
    }
    f << "#ANGGOTA\n";
    for (int i = 0; i < a.n; i++) {
        const Anggota& x = a.data[i];
        f << x.id << "|" << aman(x.nama) << "|" << aman(x.prodi) << "\n";
    }
    f << "#TRANSAKSI\n";
    for (int i = 0; i < t.n; i++) {
        const Transaksi& x = t.data[i];
        f << x.nomor << "|" << x.idAnggota << "|" << x.kodeBuku << "|"
          << x.tglPinjam.hari << "|" << x.tglPinjam.bulan << "|"
          << x.tglPinjam.tahun << "|" << x.tglKembali.hari << "|"
          << x.tglKembali.bulan << "|" << x.tglKembali.tahun << "|"
          << (x.selesai ? 1 : 0) << "|" << x.denda << "\n";
    }
    return f.good();
}

// Memecah baris berdasarkan '|'. Nilai kembalian = jumlah bagian.
static int pecah(const string& baris, string bagian[], int maks) {
    int n = 0;
    string kata = "";
    for (int i = 0; i < (int)baris.length(); i++) {
        if (baris[i] == '|') {
            if (n < maks) bagian[n] = kata;
            n++;
            kata = "";
        } else if (baris[i] != '\r') {
            kata += baris[i];
        }
    }
    if (n < maks) bagian[n] = kata;
    return n + 1;
}

// Mengubah teks menjadi bilangan bulat tidak negatif.
// false kalau teks kosong atau berisi selain angka.
static bool keAngka(const string& s, int& hasil) {
    if (s == "" || s.length() > 9) return false;
    hasil = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        hasil = hasil * 10 + (s[i] - '0');
    }
    return true;
}

static bool bacaBuku(const string& baris, DaftarBuku& b) {
    string p[7];
    if (pecah(baris, p, 7) != 7) return false;
    Buku x;
    x.kode = p[0];
    x.judul = p[1];
    x.penulis = p[2];
    if (!keAngka(p[3], x.kategori) || !keAngka(p[4], x.tahun) ||
        !keAngka(p[5], x.stok) || !keAngka(p[6], x.totalDipinjam)) {
        return false;
    }
    return tambahBuku(b, x);    // format kode dan kode ganda ikut dicek
}

static bool bacaAnggota(const string& baris, DaftarAnggota& a) {
    string p[3];
    if (pecah(baris, p, 3) != 3) return false;
    Anggota x;
    x.id = p[0];
    x.nama = p[1];
    x.prodi = p[2];
    x.sedangPinjam = 0;         // dihitung ulang dari transaksi
    return tambahAnggota(a, x);
}

static bool bacaTransaksi(const string& baris, DaftarTransaksi& t) {
    string p[11];
    if (pecah(baris, p, 11) != 11) return false;
    Transaksi x;
    int selesai = 0;
    x.idAnggota = p[1];
    x.kodeBuku = p[2];
    if (!keAngka(p[0], x.nomor) ||
        !keAngka(p[3], x.tglPinjam.hari) ||
        !keAngka(p[4], x.tglPinjam.bulan) ||
        !keAngka(p[5], x.tglPinjam.tahun) ||
        !keAngka(p[6], x.tglKembali.hari) ||
        !keAngka(p[7], x.tglKembali.bulan) ||
        !keAngka(p[8], x.tglKembali.tahun) ||
        !keAngka(p[9], selesai) || !keAngka(p[10], x.denda)) {
        return false;
    }
    if (selesai > 1) return false;
    x.selesai = (selesai == 1);
    if (!idAnggotaValid(x.idAnggota) || !kodeBukuValid(x.kodeBuku)) {
        return false;
    }
    if (!tanggalValid(x.tglPinjam)) return false;
    if (x.selesai && !tanggalValid(x.tglKembali)) return false;
    if (cariTransaksi(t, x.nomor) != nullptr) return false;
    if (t.n == t.kapasitas) perbesar(t);
    t.data[t.n] = x;
    t.n++;
    return true;
}

// Daftar harus sudah diinisialisasi dan masih kosong.
// barisRusak = jumlah baris yang dilewati karena isinya tidak valid.
bool muatData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
              const string& namaBerkas, int& barisRusak) {
    barisRusak = 0;
    ifstream f(namaBerkas);
    if (!f) return false;

    string baris;
    int bagian = 0;             // 1 = buku, 2 = anggota, 3 = transaksi
    while (getline(f, baris)) {
        if (baris != "" && baris[baris.length() - 1] == '\r') {
            baris = baris.substr(0, baris.length() - 1);
        }
        if (baris == "") continue;
        if (baris == "#BUKU") { bagian = 1; continue; }
        if (baris == "#ANGGOTA") { bagian = 2; continue; }
        if (baris == "#TRANSAKSI") { bagian = 3; continue; }

        bool ok = false;
        if (bagian == 1) ok = bacaBuku(baris, b);
        else if (bagian == 2) ok = bacaAnggota(baris, a);
        else if (bagian == 3) ok = bacaTransaksi(baris, t);
        if (!ok) barisRusak++;
    }

    // sedangPinjam dihitung dari transaksi yang belum selesai
    for (int i = 0; i < t.n; i++) {
        if (t.data[i].selesai) continue;
        Anggota* ag = cariAnggota(a, t.data[i].idAnggota);
        if (ag != nullptr) ag->sedangPinjam++;
    }
    return true;
}
