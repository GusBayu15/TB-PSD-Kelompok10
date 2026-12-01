#include <iostream>
#include "sipus.h"
using namespace std;

static int kategoriDari(const DaftarBuku& b, const string& kode) {
    for (int i = 0; i < b.n; i++) {
        if (b.data[i].kode == kode) return b.data[i].kategori;
    }
    return -1;
}

void isiRekap(const DaftarTransaksi& t,
              const DaftarBuku& b, int rekap[][JML_BULAN]) {
    for (int i = 0; i < JML_KATEGORI; i++) {          
        for (int j = 0; j < JML_BULAN; j++) {
            rekap[i][j] = 0;
        }
    }
    for (int k = 0; k < t.n; k++) {
        int kat = kategoriDari(b, t.data[k].kodeBuku);
        int bulan = t.data[k].tglPinjam.bulan - 1;   
        if (kat >= 0 && kat < JML_KATEGORI &&
            bulan >= 0 && bulan < JML_BULAN) {
            rekap[kat][bulan]++;
        }
    }
}

static string kanan(const string& s, int lebar) {
    if ((int)s.length() >= lebar) return s;
    return string(lebar - s.length(), ' ') + s;
}

static string kiri(const string& s, int lebar) {
    if ((int)s.length() >= lebar) return s.substr(0, lebar);
    return s + string(lebar - s.length(), ' ');
}

void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[]) {
    const string bulan[JML_BULAN] = {"Jan", "Feb", "Mar", "Apr",
                                     "Mei", "Jun", "Jul", "Agu",
                                     "Sep", "Okt", "Nov", "Des"};
    cout << "\nREKAP PEMINJAMAN PER KATEGORI DAN BULAN\n";
    cout << kiri("Kategori", 12);
    for (int j = 0; j < JML_BULAN; j++) cout << kanan(bulan[j], 4);
    cout << kanan("Total", 7) << "\n";
    cout << string(12 + 4 * JML_BULAN + 7, '-') << "\n";

    int totalKolom[JML_BULAN] = {0};
    int totalSemua = 0, terpopuler = -1, nilaiTerbesar = 0;
    for (int i = 0; i < JML_KATEGORI; i++) {
        int totalBaris = 0;
        cout << kiri(namaKategori[i], 12);
        for (int j = 0; j < JML_BULAN; j++) {
            cout << kanan(to_string(rekap[i][j]), 4);
            totalBaris += rekap[i][j];
            totalKolom[j] += rekap[i][j];
        }
        cout << kanan(to_string(totalBaris), 7) << "\n";
        totalSemua += totalBaris;
        if (totalBaris > nilaiTerbesar) {
            nilaiTerbesar = totalBaris;
            terpopuler = i;
        }
    }
    cout << string(12 + 4 * JML_BULAN + 7, '-') << "\n";
    cout << kiri("Total", 12);
    for (int j = 0; j < JML_BULAN; j++) {
        cout << kanan(to_string(totalKolom[j]), 4);
    }
    cout << kanan(to_string(totalSemua), 7) << "\n";

    if (terpopuler == -1) {
        cout << ">> Belum ada data peminjaman.\n";
    } else {
        cout << ">> Kategori terpopuler: " << namaKategori[terpopuler]
             << " (" << nilaiTerbesar << " kali dipinjam)\n";
    }
}