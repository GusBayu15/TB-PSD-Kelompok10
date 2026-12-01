#include <iostream>
#include "sipus.h"
using namespace std;

bool inputHabis = false;

const string BERKAS_DATA = "sipus_data.txt";

bool spasi(char c) {
    return c == ' ' || c == '\t' || c == '\r';
}

string bacaBaris(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) {
        inputHabis = true;
        return "";
    }
    int awal = 0, akhir = (int)s.length() - 1;
    while (awal <= akhir && spasi(s[awal])) awal++;
    while (akhir >= awal && spasi(s[akhir])) akhir--;
    return s.substr(awal, akhir - awal + 1);
}

string bacaTeks(const string& prompt) {
    while (true) {
        string s = bacaBaris(prompt);
        if (inputHabis || s != "") return s;
        cout << ">> Masukan tidak boleh kosong.\n";
    }
}

int bacaAngka(const string& prompt, int minimum, int maksimum) {
    while (true) {
        string s = bacaBaris(prompt);
        if (inputHabis) return minimum;
        bool valid = (s != "" && s.length() <= 9);
        for (int i = 0; i < (int)s.length() && valid; i++) {
            if (s[i] < '0' || s[i] > '9') valid = false;
        }
        if (valid) {
            int nilai = 0;
            for (int i = 0; i < (int)s.length(); i++) {
                nilai = nilai * 10 + (s[i] - '0');
            }
            if (nilai >= minimum && nilai <= maksimum) return nilai;
        }
        cout << ">> Masukkan angka " << minimum << " sampai "
             << maksimum << ".\n";
    }
}

void tampilPilihanKategori() {
    for (int i = 0; i < JML_KATEGORI; i++) {
        cout << "   " << i << " = " << namaKategoriBuku(i) << "\n";
    }
}

void isiDataBuku(Buku& b) {
    b.judul = bacaTeks("Judul      : ");
    b.penulis = bacaTeks("Penulis    : ");
    cout << "Kategori:\n";
    tampilPilihanKategori();
    b.kategori = bacaAngka("Kategori   : ", 0, JML_KATEGORI - 1);
    b.tahun = bacaAngka("Tahun      : ", 1900, 2026);
    b.stok = bacaAngka("Stok       : ", 0, 999);
}

void menuTambahBuku(DaftarBuku& buku) {
    Buku b;
    b.kode = bacaTeks("Kode buku  : ");
    if (inputHabis) return;
    if (!kodeBukuValid(b.kode)) {
        cout << ">> Gagal. Format kode harus BK-xxx, contoh BK-001.\n";
        return;
    }
    if (cariKode(buku, b.kode) != nullptr) {
        cout << ">> Gagal. Kode " << b.kode
             << " sudah dipakai buku lain.\n";
        return;
    }
    isiDataBuku(b);
    if (inputHabis) return;
    b.totalDipinjam = 0;
    int kapasitasLama = buku.kapasitas;
    if (tambahBuku(buku, b)) {
        cout << ">> Buku berhasil ditambahkan. Isi array: " << buku.n
             << "/" << buku.kapasitas << "\n";
        if (buku.kapasitas > kapasitasLama) {
            cout << ">> Kapasitas array diperbesar dari " << kapasitasLama
                 << " menjadi " << buku.kapasitas << "\n";
        }
    } else {
        cout << ">> Gagal menambahkan buku.\n";
    }
}

void menuUbahBuku(DaftarBuku& buku) {
    string kode = bacaTeks("Kode buku yang diubah : ");
    if (inputHabis) return;
    Buku* p = cariKode(buku, kode);
    if (p == nullptr) {
        cout << ">> Buku dengan kode " << kode << " tidak ditemukan.\n";
        return;
    }
    cout << "Data lama: " << p->judul << " | " << p->penulis
         << " | stok " << p->stok << "\n";
    Buku baru;
    isiDataBuku(baru);
    if (inputHabis) return;
    if (ubahBuku(buku, kode, baru)) {
        cout << ">> Data buku berhasil diubah.\n";
    } else {
        cout << ">> Gagal mengubah data buku.\n";
    }
}

void menuHapusBuku(DaftarBuku& buku, const DaftarTransaksi& transaksi) {
    string kode = bacaTeks("Kode buku yang dihapus : ");
    if (inputHabis) return;
    if (cariKode(buku, kode) == nullptr) {
        cout << ">> Buku dengan kode " << kode << " tidak ditemukan.\n";
        return;
    }
    if (masihDipinjam(transaksi, kode)) {
        cout << ">> Gagal. Buku masih dipinjam, tidak boleh dihapus.\n";
        return;
    }
    if (hapusBuku(buku, kode)) {
        cout << ">> Buku " << kode << " berhasil dihapus.\n";
    }
}

void menuBuku(DaftarBuku& buku, const DaftarTransaksi& transaksi) {
    int pilih;
    do {
        cout << "\n--- Kelola Buku ---\n"
             << "1. Tambah Buku\n2. Ubah Buku\n3. Hapus Buku\n"
             << "4. Tampilkan Buku\n0. Kembali\n";
        pilih = bacaAngka("Pilihan: ", 0, 4);
        if (inputHabis) return;
        switch (pilih) {
            case 1: menuTambahBuku(buku); break;
            case 2: menuUbahBuku(buku); break;
            case 3: menuHapusBuku(buku, transaksi); break;
            case 4: tampilBuku(buku); break;
        }
    } while (pilih != 0);
}

void menuTambahAnggota(DaftarAnggota& anggota) {
    Anggota a;
    a.id = bacaTeks("ID anggota : ");
    if (inputHabis) return;
    if (!idAnggotaValid(a.id)) {
        cout << ">> Gagal. Format ID harus AG-xxx, contoh AG-001.\n";
        return;
    }
    if (cariAnggota(anggota, a.id) != nullptr) {
        cout << ">> Gagal. ID " << a.id << " sudah terdaftar.\n";
        return;
    }
    a.nama = bacaTeks("Nama       : ");
    a.prodi = bacaTeks("Prodi      : ");
    if (inputHabis) return;
    a.sedangPinjam = 0;
    int kapasitasLama = anggota.kapasitas;
    if (tambahAnggota(anggota, a)) {
        cout << ">> Anggota berhasil ditambahkan. Isi array: "
             << anggota.n
             << "/" << anggota.kapasitas << "\n";
        if (anggota.kapasitas > kapasitasLama) {
            cout << ">> Kapasitas array diperbesar dari " << kapasitasLama
                 << " menjadi " << anggota.kapasitas << "\n";
        }
    } else {
        cout << ">> Gagal menambahkan anggota.\n";
    }
}

void menuUbahAnggota(DaftarAnggota& anggota) {
    string id = bacaTeks("ID anggota yang diubah : ");
    if (inputHabis) return;
    Anggota* p = cariAnggota(anggota, id);
    if (p == nullptr) {
        cout << ">> Anggota dengan ID " << id << " tidak ditemukan.\n";
        return;
    }
    cout << "Data lama: " << p->nama << " | " << p->prodi << "\n";
    Anggota baru;
    baru.nama = bacaTeks("Nama baru  : ");
    baru.prodi = bacaTeks("Prodi baru : ");
    if (inputHabis) return;
    if (ubahAnggota(anggota, id, baru)) {
        cout << ">> Data anggota berhasil diubah.\n";
    }
}

void menuAnggota(DaftarAnggota& anggota) {
    int pilih;
    do {
        cout << "\n--- Kelola Anggota ---\n"
             << "1. Tambah Anggota\n2. Ubah Anggota\n"
             << "3. Tampilkan Anggota\n0. Kembali\n";
        pilih = bacaAngka("Pilihan: ", 0, 3);
        if (inputHabis) return;
        switch (pilih) {
            case 1: menuTambahAnggota(anggota); break;
            case 2: menuUbahAnggota(anggota); break;
            case 3: tampilAnggota(anggota); break;
        }
    } while (pilih != 0);
}

// Membaca tanggal dengan format "hari bulan tahun", contoh 3 10 2026
Tanggal bacaTanggal(const string& prompt) {
    while (true) {
        string s = bacaBaris(prompt);
        Tanggal tgl = {0, 0, 0};
        if (inputHabis) return tgl;
        int angka[3] = {0, 0, 0}, ke = 0;
        bool valid = true, adaDigit = false;
        for (int i = 0; i < (int)s.length() && valid; i++) {
            char c = s[i];
            if (c >= '0' && c <= '9') {
                if (angka[ke] > 9999) valid = false;
                else angka[ke] = angka[ke] * 10 + (c - '0');
                adaDigit = true;
            } else if (c == ' ' || c == '/' || c == '-') {
                if (adaDigit) { ke++; adaDigit = false; }
                if (ke > 2) valid = false;
            } else {
                valid = false;
            }
        }
        if (adaDigit) ke++;
        tgl = {angka[0], angka[1], angka[2]};
        if (valid && ke == 3 && tanggalValid(tgl)) return tgl;
        cout << ">> Tanggal tidak valid. Gunakan format hari bulan tahun, "
             << "contoh 3 11 2026.\n";
    }
}

string teksTanggal(const Tanggal& tgl) {
    return to_string(tgl.hari) + "/" + to_string(tgl.bulan) + "/"
           + to_string(tgl.tahun);
}

void menuPinjam(DaftarBuku& buku, DaftarAnggota& anggota,
                DaftarTransaksi& transaksi) {
    string id = bacaTeks("ID anggota : ");
    if (inputHabis) return;
    Anggota* ag = cariAnggota(anggota, id);
    if (ag == nullptr) {
        cout << ">> Gagal. Anggota " << id << " tidak terdaftar.\n";
        return;
    }
    if (ag->sedangPinjam >= MAKS_PINJAM) {
        cout << ">> Gagal. " << ag->nama << " sudah meminjam "
             << MAKS_PINJAM << " buku (batas maksimal).\n";
        return;
    }
    string kode = bacaTeks("Kode buku  : ");
    if (inputHabis) return;
    Buku* bk = cariKode(buku, kode);
    if (bk == nullptr) {
        cout << ">> Gagal. Buku " << kode << " tidak ditemukan.\n";
        return;
    }
    if (bk->stok <= 0) {
        cout << ">> Gagal. Stok buku " << kode << " sedang habis.\n";
        return;
    }
    Tanggal tgl = bacaTanggal("Tanggal    : ");
    if (inputHabis) return;
    int kapasitasLama = transaksi.kapasitas;
    if (pinjamBuku(transaksi, buku, anggota, id, kode, tgl)) {
        Tanggal batas = tambahHari(tgl, LAMA_PINJAM);
        cout << ">> Berhasil. Nomor transaksi: "
             << transaksi.data[transaksi.n - 1].nomor << "\n"
             << ">> Batas kembali: " << teksTanggal(batas)
             << " (" << LAMA_PINJAM << " hari)\n";
        if (transaksi.kapasitas > kapasitasLama) {
            cout << ">> Kapasitas array transaksi diperbesar dari "
                 << kapasitasLama << " menjadi " << transaksi.kapasitas
                 << "\n";
        }
    } else {
        cout << ">> Gagal mencatat peminjaman.\n";
    }
}

void menuKembali(DaftarBuku& buku, DaftarAnggota& anggota,
                 DaftarTransaksi& transaksi) {
    bool adaAktif = false;
    for (int i = 0; i < transaksi.n; i++) {
        if (!transaksi.data[i].selesai) adaAktif = true;
    }
    tampilTransaksiAktif(transaksi);
    if (!adaAktif) return;
    int nomor = bacaAngka("Nomor transaksi : ", 1, 999999);
    if (inputHabis) return;
    Transaksi* tr = cariTransaksi(transaksi, nomor);
    if (tr == nullptr || tr->selesai) {
        cout << ">> Gagal. Transaksi " << nomor
             << " tidak ada atau sudah selesai.\n";
        return;
    }
    Tanggal tgl = bacaTanggal("Tanggal kembali : ");
    if (inputHabis) return;
    if (selisihHari(tr->tglPinjam, tgl) < 0) {
        cout << ">> Gagal. Tanggal kembali lebih awal dari tanggal pinjam ("
             << teksTanggal(tr->tglPinjam) << ").\n";
        return;
    }
    int hariTelat = 0, denda = 0;
    hitungDenda(tr->tglPinjam, tgl, hariTelat, denda);
    string kode = tr->kodeBuku;
    if (kembalikanBuku(transaksi, buku, anggota, nomor, tgl)) {
        cout << ">> Buku " << kode << " berhasil dikembalikan.\n";
        if (hariTelat > 0) {
            cout << ">> Terlambat " << hariTelat << " hari. Denda: Rp"
                 << denda << "\n";
        } else {
            cout << ">> Tepat waktu. Tidak ada denda.\n";
        }
    } else {
        cout << ">> Gagal memproses pengembalian.\n";
    }
}

void menuLaporan(const DaftarBuku& buku, const DaftarAnggota& anggota,
                 const DaftarTransaksi& transaksi) {
    int pilih;
    do {
        cout << "\n--- Laporan ---\n"
             << "1. Rekap Peminjaman Bulanan\n2. Total Denda\n"
             << "3. Riwayat Transaksi Anggota\n0. Kembali\n";
        pilih = bacaAngka("Pilihan: ", 0, 3);
        if (inputHabis) return;
        if (pilih == 1) {
            int rekap[JML_KATEGORI][JML_BULAN];
            string nama[JML_KATEGORI];
            for (int i = 0; i < JML_KATEGORI; i++) {
                nama[i] = namaKategoriBuku(i);
            }
            isiRekap(transaksi, buku, rekap);
            tampilRekap(rekap, nama);
        } else if (pilih == 2) {
            cout << ">> Total denda seluruh transaksi: Rp"
                 << totalDendaRekursif(transaksi.data, transaksi.n) << "\n";
        } else if (pilih == 3) {
            string id = bacaTeks("ID anggota : ");
            if (inputHabis) return;
            string namaAg = "";      // dicari tanpa mengubah data
            for (int i = 0; i < anggota.n; i++) {
                if (anggota.data[i].id == id) namaAg = anggota.data[i].nama;
            }
            if (namaAg == "") {
                cout << ">> Anggota " << id << " tidak terdaftar.\n";
                continue;
            }
            cout << "Riwayat " << namaAg << ":\n"
                 << "No   Anggota Buku    Tgl Pinjam  Tgl Kembali "
                 << "Status    Denda\n";
            int jumlah = riwayatRekursif(transaksi.data, transaksi.n, id);
            if (jumlah == 0) cout << ">> Belum ada riwayat transaksi.\n";
        }
    } while (pilih != 0);
}

// F6: daftar buku bisa diurutkan dulu sebelum ditampilkan
void menuDaftarBuku(DaftarBuku& buku) {
    if (buku.n == 0) {
        tampilBuku(buku);
        return;
    }
    cout << "Urutkan berdasarkan:\n"
         << "1. Kode\n2. Judul\n3. Jumlah dipinjam (terbanyak dulu)\n"
         << "0. Tanpa pengurutan\n";
    int pilih = bacaAngka("Pilihan: ", 0, 3);
    if (inputHabis) return;
    if (pilih == 1) urutkanKode(buku);
    else if (pilih == 2) urutkanJudul(buku);
    else if (pilih == 3) urutkanDipinjam(buku);
    tampilBuku(buku);
}

// F5: cari berdasarkan potongan judul atau berdasarkan kode
void menuCariBuku(DaftarBuku& buku) {
    int pilih;
    do {
        cout << "\n--- Cari Buku ---\n"
             << "1. Cari Berdasarkan Judul\n2. Cari Berdasarkan Kode\n"
             << "0. Kembali\n";
        pilih = bacaAngka("Pilihan: ", 0, 2);
        if (inputHabis) return;
        if (pilih == 1) {
            string kata = bacaTeks("Potongan judul : ");
            if (inputHabis) return;
            cariJudul(buku, kata);
        } else if (pilih == 2) {
            string kode = bacaTeks("Kode buku      : ");
            if (inputHabis) return;
            if (!kodeBukuValid(kode)) {
                cout << ">> Format kode harus BK-xxx, contoh BK-001.\n";
                continue;
            }
            urutkanKode(buku);   // binary search butuh data yang urut
            int pos = binarySearchKode(buku.data, 0, buku.n - 1, kode);
            if (pos == -1) {
                cout << ">> Buku dengan kode " << kode
                     << " tidak ditemukan.\n";
                continue;
            }
            const Buku& b = buku.data[pos];
            cout << ">> Ditemukan pada indeks " << pos
                 << " (data diurutkan berdasarkan kode)\n"
                 << "   Judul    : " << b.judul << "\n"
                 << "   Penulis  : " << b.penulis << "\n"
                 << "   Kategori : " << namaKategoriBuku(b.kategori) << "\n"
                 << "   Tahun    : " << b.tahun << "\n"
                 << "   Stok     : " << b.stok << "\n"
                 << "   Dipinjam : " << b.totalDipinjam << " kali\n";
        }
    } while (pilih != 0);
}

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    inisialisasi(buku, 4);       
    inisialisasi(anggota, 4);     
    inisialisasi(transaksi, 4);

    int barisRusak = 0;
    if (muatData(buku, anggota, transaksi, BERKAS_DATA, barisRusak)) {
        cout << ">> Data dimuat dari " << BERKAS_DATA << ": " << buku.n
             << " buku, " << anggota.n << " anggota, " << transaksi.n
             << " transaksi.\n";
        if (barisRusak > 0) {
            cout << ">> " << barisRusak << " baris rusak dilewati.\n";
        }
    } else {
        cout << ">> Berkas " << BERKAS_DATA << " belum ada. "
             << "Program dimulai dengan data kosong.\n";
    }

    int pilihan;
    do {
        cout << "\n===== SiPus: Perpustakaan Mini =====\n"
             << "1. Kelola Buku       5. Kembalikan Buku\n"
             << "2. Kelola Anggota    6. Cari Buku\n"
             << "3. Daftar Buku       7. Laporan Bulanan\n"
             << "4. Pinjam Buku       0. Keluar\n";
        pilihan = bacaAngka("Pilihan: ", 0, 7);
        if (inputHabis) break;
        switch (pilihan) {
            case 1: menuBuku(buku, transaksi); break;
            case 2: menuAnggota(anggota); break;
            case 3: menuDaftarBuku(buku); break;
            case 4: menuPinjam(buku, anggota, transaksi); break;
            case 5: menuKembali(buku, anggota, transaksi); break;
            case 6: menuCariBuku(buku); break;
            case 7: menuLaporan(buku, anggota, transaksi); break;
        }
    } while (pilihan != 0 && !inputHabis);

    if (simpanData(buku, anggota, transaksi, BERKAS_DATA)) {
        cout << ">> Data disimpan ke " << BERKAS_DATA << ".\n";
    } else {
        cout << ">> Gagal menyimpan data ke " << BERKAS_DATA << ".\n";
    }

    bebaskan(buku);               
    bebaskan(anggota);
    bebaskan(transaksi);
    cout << "Terima kasih telah menggunakan SiPus.\n";
    return 0;
}