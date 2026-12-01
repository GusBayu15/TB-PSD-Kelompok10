#include <iostream>
#include "sipus.h"
using namespace std;

void inisialisasi(DaftarTransaksi& t, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    t.data = new Transaksi[kapasitasAwal];
    t.n = 0;
    t.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarTransaksi& t) {
    delete[] t.data;
    t.data = nullptr;
    t.n = 0;
    t.kapasitas = 0;
}

void perbesar(DaftarTransaksi& t) {
    int kapasitasBaru = t.kapasitas * 2;
    Transaksi* baru = new Transaksi[kapasitasBaru];
    for (int i = 0; i < t.n; i++) {
        baru[i] = t.data[i];
    }
    delete[] t.data;
    t.data = baru;
    t.kapasitas = kapasitasBaru;
}

bool masihDipinjam(const DaftarTransaksi& t, const string& kodeBk) {
    for (int i = 0; i < t.n; i++) {
        if (t.data[i].kodeBuku == kodeBk && !t.data[i].selesai) {
            return true;
        }
    }
    return false;
}

static bool kabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
}

static int hariDalamBulan(int bulan, int tahun) {
    const int jumlah[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan == 2 && kabisat(tahun)) return 29;
    return jumlah[bulan - 1];
}

bool tanggalValid(const Tanggal& tgl) {
    if (tgl.tahun < 2000 || tgl.tahun > 2100) return false;
    if (tgl.bulan < 1 || tgl.bulan > 12) return false;
    int maks = hariDalamBulan(tgl.bulan, tgl.tahun);
    return tgl.hari >= 1 && tgl.hari <= maks;
}

// Mengubah tanggal menjadi nomor hari sejak 1 Januari 2000
static int nomorHari(const Tanggal& tgl) {
    int total = 0;
    for (int th = 2000; th < tgl.tahun; th++) {
        total += kabisat(th) ? 366 : 365;
    }
    for (int bl = 1; bl < tgl.bulan; bl++) {
        total += hariDalamBulan(bl, tgl.tahun);
    }
    return total + tgl.hari - 1;
}

// Selisih hari dari tanggal awal ke tanggal akhir
int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return nomorHari(akhir) - nomorHari(awal);
}

// Menghasilkan tanggal baru yang maju sebanyak jumlahHari
Tanggal tambahHari(const Tanggal& tgl, int jumlahHari) {
    Tanggal hasil = tgl;
    for (int i = 0; i < jumlahHari; i++) {
        hasil.hari++;
        if (hasil.hari > hariDalamBulan(hasil.bulan, hasil.tahun)) {
            hasil.hari = 1;
            hasil.bulan++;
            if (hasil.bulan > 12) { hasil.bulan = 1; hasil.tahun++; }
        }
    }
    return hasil;
}

void hitungDenda(const Tanggal& pinjam, const Tanggal& kembali,
                 int& hariTelat, int& denda) {
    int lama = selisihHari(pinjam, kembali);
    hariTelat = lama > LAMA_PINJAM ? lama - LAMA_PINJAM : 0;
    denda = hariTelat * DENDA_HARIAN;
}

Transaksi* cariTransaksi(DaftarTransaksi& t, int nomor) {
    for (int i = 0; i < t.n; i++) {
        if (t.data[i].nomor == nomor) return &t.data[i];
    }
    return nullptr;
}

bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a, const string& idAg,
                const string& kodeBk, const Tanggal& tgl) {
    Anggota* ag = cariAnggota(a, idAg);
    Buku* bk = cariKode(b, kodeBk);
    if (ag == nullptr || bk == nullptr) return false;   // harus terdaftar
    if (bk->stok <= 0) return false;                     // stok habis
    if (ag->sedangPinjam >= MAKS_PINJAM) return false;   // batas 3 buku
    if (!tanggalValid(tgl)) return false;

    if (t.n == t.kapasitas) perbesar(t);
    Transaksi baru;
    baru.nomor = (t.n == 0) ? 1 : t.data[t.n - 1].nomor + 1;
    baru.idAnggota = idAg;
    baru.kodeBuku = kodeBk;
    baru.tglPinjam = tgl;
    baru.tglKembali = {0, 0, 0};
    baru.selesai = false;
    baru.denda = 0;
    t.data[t.n] = baru;
    t.n++;

    bk->stok--;            
    bk->totalDipinjam++;
    ag->sedangPinjam++;
    return true;
}

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                    DaftarAnggota& a, int nomor,
                    const Tanggal& tgl) {
    Transaksi* tr = cariTransaksi(t, nomor);
    if (tr == nullptr || tr->selesai) return false;
    if (!tanggalValid(tgl)) return false;
    // tanggal kembali tidak boleh sebelum tanggal pinjam
    if (selisihHari(tr->tglPinjam, tgl) < 0) return false;

    int hariTelat = 0, denda = 0;
    hitungDenda(tr->tglPinjam, tgl, hariTelat, denda);
    tr->tglKembali = tgl;
    tr->selesai = true;
    tr->denda = denda;

    Buku* bk = cariKode(b, tr->kodeBuku);
    if (bk != nullptr) bk->stok++;
    Anggota* ag = cariAnggota(a, tr->idAnggota);
    if (ag != nullptr && ag->sedangPinjam > 0) ag->sedangPinjam--;
    return true;
}

// Total denda = denda elemen terakhir + total denda sisa array
int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) return 0;                                 
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

static string teksTanggal(const Tanggal& tgl) {
    if (tgl.hari == 0) return "-";
    return to_string(tgl.hari) + "/" + to_string(tgl.bulan) + "/"
           + to_string(tgl.tahun);
}

static string kolom(const string& s, int lebar) {
    if ((int)s.length() >= lebar) return s.substr(0, lebar - 1) + " ";
    return s + string(lebar - s.length(), ' ');
}

static void cetakTransaksi(const Transaksi& tr) {
    cout << kolom(to_string(tr.nomor), 5) << kolom(tr.idAnggota, 8)
         << kolom(tr.kodeBuku, 8) << kolom(teksTanggal(tr.tglPinjam), 12)
         << kolom(teksTanggal(tr.tglKembali), 12)
         << kolom(tr.selesai ? "Kembali" : "Dipinjam", 10)
         << "Rp" << tr.denda << "\n";
}

int riwayatRekursif(const Transaksi arr[], int n, const string& idAg) {
    if (n <= 0) return 0;                                  
    int jumlah = riwayatRekursif(arr, n - 1, idAg);  
    if (arr[n - 1].idAnggota == idAg) {
        cetakTransaksi(arr[n - 1]);
        jumlah++;
    }
    return jumlah;
}

// Daftar transaksi yang bukunya belum dikembalikan
void tampilTransaksiAktif(const DaftarTransaksi& t) {
    int aktif = 0;
    for (int i = 0; i < t.n; i++) {
        if (!t.data[i].selesai) aktif++;
    }
    if (aktif == 0) {
        cout << ">> Tidak ada buku yang sedang dipinjam.\n";
        return;
    }
    cout << "No   Anggota Buku    Tgl Pinjam  Tgl Kembali "
         << "Status    Denda\n";
    for (int i = 0; i < t.n; i++) {
        if (!t.data[i].selesai) cetakTransaksi(t.data[i]);
    }
}