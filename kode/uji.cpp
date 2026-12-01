#include <iostream>
#include <fstream>
#include "sipus.h"
using namespace std;

int lulus = 0, gagal = 0;

void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

int main() {

    DaftarBuku b;
    inisialisasi(b, 2);
    tambahBuku(b, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 0});
    tambahBuku(b, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 0});
    tambahBuku(b, {"BK-003", "Basis Data", "Sari", 1, 2022, 2, 0});
    cek(b.n == 3 && b.kapasitas >= 3, "F1 array buku membesar");
    Buku ganda = {"BK-001", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(b, ganda), "F1 kode buku ganda ditolak");
    Buku salah = {"BK1", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(b, salah), "F1 format kode salah ditolak");
    tambahBuku(b, {"BK-009", "Buku Hapus", "Tes", 4, 2020, 1, 0});
    cek(hapusBuku(b, "BK-009") && cariKode(b, "BK-009") == nullptr,
        "F1 hapus buku");

    DaftarAnggota a;
    inisialisasi(a, 4);
    cek(!tambahAnggota(a, {"AG01", "Salah", "TI", 0}),
        "F2 format ID salah ditolak");
    tambahAnggota(a, {"AG-001", "Komang", "TI", 2});
    tambahAnggota(a, {"AG-002", "Gede", "TE", 0});
    cek(cariAnggota(a, "AG-001")->sedangPinjam == 0,
        "F2 anggota baru mulai dari 0 pinjaman");

    DaftarTransaksi t;
    inisialisasi(t, 4);
    Tanggal t1 = {1, 11, 2026};
    bool ok = pinjamBuku(t, b, a, "AG-001", "BK-002", t1);
    cek(ok && cariKode(b, "BK-002")->stok == 2 &&
        cariKode(b, "BK-002")->totalDipinjam == 1 &&
        cariAnggota(a, "AG-001")->sedangPinjam == 1,
        "F3 pinjam mengubah stok, totalDipinjam, dan sedangPinjam");
    pinjamBuku(t, b, a, "AG-002", "BK-001", t1);      
    cek(!pinjamBuku(t, b, a, "AG-001", "BK-001", t1),
        "F3 pinjam buku dengan stok 0 ditolak");
    pinjamBuku(t, b, a, "AG-001", "BK-002", t1);
    pinjamBuku(t, b, a, "AG-001", "BK-003", {5, 12, 2026});
    cek(!pinjamBuku(t, b, a, "AG-001", "BK-003", t1),
        "F3 pinjam buku ke-4 ditolak (batas 3)");
    cek(!pinjamBuku(t, b, a, "AG-099", "BK-003", t1),
        "F3 anggota tidak terdaftar ditolak");
    cek(!pinjamBuku(t, b, a, "AG-002", "BK-099", t1),
        "F3 buku tidak ditemukan ditolak");
    cek(!pinjamBuku(t, b, a, "AG-002", "BK-003", {31, 2, 2026}),
        "F3 tanggal tidak valid ditolak");
    pinjamBuku(t, b, a, "AG-002", "BK-003", {10, 11, 2026});
    cek(t.n == 5 && t.kapasitas >= 5, "F3 array transaksi membesar");
    cek(masihDipinjam(t, "BK-002"), "F3 buku dipinjam terdeteksi");

    int hariTelat = 0, denda = 0;
    hitungDenda({1, 11, 2026}, {11, 11, 2026}, hariTelat, denda);
    cek(hariTelat == 3 && denda == 3000,
        "F4 parameter keluaran hari telat dan denda");
    cek(selisihHari({28, 2, 2028}, {1, 3, 2028}) == 2,
        "F4 selisih hari pada tahun kabisat");
    cek(kembalikanBuku(t, b, a, 1, {8, 11, 2026}) &&
        cariTransaksi(t, 1)->denda == 0,
        "F4 kembali tepat waktu tanpa denda");
    cek(kembalikanBuku(t, b, a, 2, {11, 11, 2026}) &&
        cariTransaksi(t, 2)->denda == 3000 &&
        cariKode(b, "BK-001")->stok == 1,
        "F4 kembali terlambat 3 hari, denda Rp3000, stok kembali");
    cek(!kembalikanBuku(t, b, a, 2, {12, 11, 2026}),
        "F4 transaksi yang sudah selesai ditolak");
    cek(!kembalikanBuku(t, b, a, 3, {30, 10, 2026}),
        "F4 tanggal kembali sebelum tanggal pinjam ditolak");

    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, b, rekap);
    cek(rekap[0][10] == 3 && rekap[1][10] == 1 && rekap[1][11] == 1,
        "F7 rekap per kategori dan bulan");

    cek(totalDendaRekursif(t.data, t.n) == 3000,
        "F8 total denda rekursif");
    cout << "   (riwayat AG-002 yang ditampilkan fungsi rekursif)\n";
    cek(riwayatRekursif(t.data, t.n, "AG-002") == 2,
        "F8 riwayat transaksi rekursif");

    // ---------- F5 dan F6: pencarian dan pengurutan ----------
    DaftarBuku d;
    inisialisasi(d, 2);
    tambahBuku(d, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 0});
    tambahBuku(d, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 0});
    tambahBuku(d, {"BK-003", "Basis Data", "Sari", 1, 2022, 2, 0});
    urutkanKode(d);
    int pos = binarySearchKode(d.data, 0, d.n - 1, "BK-003");
    cek(pos == 2, "F5 binary search rekursif");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-001") == 0,
        "F5 binary search elemen pertama");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-777") == -1,
        "F5 cari kode yang tidak ada menghasilkan -1");
    cek(binarySearchKode(d.data, 0, -1, "BK-001") == -1,
        "F5 binary search pada array kosong");
    cek(hurufKecil("Struktur DATA") == "struktur data",
        "F5 konversi huruf kecil");
    cek(judulCocok("Struktur Data", "DATA") &&
        judulCocok("Basis Data", "basis d"),
        "F5 cari potongan judul tidak peka huruf besar/kecil");
    cek(!judulCocok("Algoritma", "data") && !judulCocok("Algoritma", ""),
        "F5 judul yang tidak cocok ditolak");
    cek(d.data[0].kode == "BK-001" && d.data[1].kode == "BK-002" &&
        d.data[2].kode == "BK-003", "F6 urut berdasarkan kode");
    cek(d.data[0].judul == "Algoritma" && d.data[0].penulis == "Budi" &&
        d.data[0].stok == 1, "F6 record ditukar utuh");
    urutkanJudul(d);
    cek(d.data[0].judul == "Algoritma" && d.data[1].judul == "Basis Data" &&
        d.data[2].judul == "Struktur Data", "F6 urut berdasarkan judul");
    cariKode(d, "BK-003")->totalDipinjam = 5;
    cariKode(d, "BK-001")->totalDipinjam = 2;
    urutkanDipinjam(d);
    cek(d.data[0].kode == "BK-003" && d.data[1].kode == "BK-001" &&
        d.data[2].kode == "BK-002", "F6 urut berdasarkan jumlah dipinjam");
    bebaskan(d);

    // ---------- Fitur tambahan: simpan dan muat berkas ----------
    cek(simpanData(b, a, t, "uji_data.txt"),
        "Berkas data berhasil disimpan");
    DaftarBuku b2;
    DaftarAnggota a2;
    DaftarTransaksi t2;
    inisialisasi(b2, 4);
    inisialisasi(a2, 4);
    inisialisasi(t2, 4);
    int rusak = -1;
    cek(muatData(b2, a2, t2, "uji_data.txt", rusak) && rusak == 0 &&
        b2.n == b.n && a2.n == a.n && t2.n == t.n,
        "Berkas data dimuat dengan jumlah record yang sama");
    cek(cariKode(b2, "BK-001")->stok == cariKode(b, "BK-001")->stok &&
        cariAnggota(a2, "AG-001")->sedangPinjam ==
        cariAnggota(a, "AG-001")->sedangPinjam,
        "Stok dan jumlah pinjaman sama setelah dimuat");
    cek(cariTransaksi(t2, 2)->selesai &&
        totalDendaRekursif(t2.data, t2.n) == 3000,
        "Status dan denda transaksi sama setelah dimuat");
    bebaskan(b2);
    bebaskan(a2);
    bebaskan(t2);

    ofstream rusakF("uji_rusak.txt");
    rusakF << "#BUKU\nBK-010|Jaringan|Andi|2|2021|1|0\nBK-XYZ|Salah\n"
           << "#ANGGOTA\nAG-010|Dewi|TI\n#TRANSAKSI\n1|AG-010|BK-010|1\n";
    rusakF.close();
    inisialisasi(b2, 4);
    inisialisasi(a2, 4);
    inisialisasi(t2, 4);
    cek(muatData(b2, a2, t2, "uji_rusak.txt", rusak) && rusak == 2 &&
        b2.n == 1 && a2.n == 1 && t2.n == 0,
        "Baris rusak di berkas dilewati");
    cek(!muatData(b2, a2, t2, "berkas_tidak_ada.txt", rusak),
        "Berkas yang tidak ada ditolak");
    bebaskan(b2);
    bebaskan(a2);
    bebaskan(t2);

    bebaskan(b);
    bebaskan(a);
    bebaskan(t);
    cek(b.data == nullptr && a.data == nullptr && t.data == nullptr,
        "memori seluruh daftar dibebaskan");

    cout << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}