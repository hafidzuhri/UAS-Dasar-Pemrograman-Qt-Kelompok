/*
 * ====================================================================
 *  FILE  : file/fileBerkas.cpp
 *  TUGAS : ANGGOTA 1
 * ====================================================================
 *  Berisi 6 fungsi Anggota 1:
 *    1. muatDataBerkas    (baca berkas.csv)
 *    2. simpanDataBerkas  (tulis berkas.csv)
 *    3. salinFile         (menyalin file)
 *    4. tambahBerkas      (fitur Tambah Berkas)
 *    5. hapusBerkas       (fitur Hapus Berkas)
 *    6. cekBerkasHilang   (fitur Cek Berkas Hilang)
 *
 *  Catatan: tambahBerkas, hapusBerkas, dan cekBerkasHilang memakai
 *  buatLokasiBerkas() yang dibuat Anggota 3 (ada di logika/lokasi.cpp).
 */

#include <fstream>      // ifstream, ofstream (baca/tulis file)
#include <sstream>      // stringstream (memecah baris per koma)
#include <QString>      // tipe teks milik Qt
#include <QDir>         // QDir::mkpath  -> membuat folder bertingkat
#include <QFile>        // QFile::exists, QFile::remove
#include "fileBerkas.h"
#include "logika.h"     // untuk buatLokasiBerkas()


// ====================================================================
// 1. muatDataBerkas
//    Membaca berkas.csv, memecah setiap baris per koma, lalu mengisinya
//    ke struct Berkas dan memasukkannya ke vector.
//    Baris rusak dilewati. false jika berkas.csv belum ada
//    (misalnya saat aplikasi pertama kali dijalankan).
// ====================================================================
bool muatDataBerkas(const string& namaFile, vector<Berkas>& daftar)
{
    ifstream masuk(namaFile);          // buka file untuk DIBACA
    if (!masuk) return false;          // gagal dibuka -> file belum ada

    daftar.clear();                    // kosongkan dulu supaya tidak dobel

    string baris;
    while (getline(masuk, baris)) {    // baca satu baris sampai habis
        // Buang karakter '\r' di akhir baris (file dari Windows bisa punya)
        if (!baris.empty() && baris.back() == '\r') baris.pop_back();

        // Pecah baris per koma menjadi 9 bagian
        stringstream ss(baris);
        string bagian[9];
        int jumlah = 0;
        while (jumlah < 9 && getline(ss, bagian[jumlah], ',')) {
            jumlah++;
        }
        if (jumlah < 9) continue;      // kolom kurang -> baris rusak, lewati

        try {
            Berkas b;
            b.id        = stoi(bagian[0]);   // stoi = ubah teks jadi angka
            b.kategori  = bagian[1];
            b.semester  = stoi(bagian[2]);
            b.namaMK    = bagian[3];
            b.jenis     = bagian[4];
            b.minggu    = stoi(bagian[5]);
            b.subJenis  = bagian[6];
            b.subFolder = bagian[7];
            b.namaFile  = bagian[8];
            daftar.push_back(b);               // masukkan ke vector
        } catch (...) {
            continue;                  // angka tidak valid -> baris rusak, lewati
        }
    }
    return true;
}


// ====================================================================
// 2. simpanDataBerkas
//    Menulis seluruh isi vector ke berkas.csv memakai ofstream.
//    Satu berkas = satu baris, kolom dipisah koma.
// ====================================================================
bool simpanDataBerkas(const string& namaFile, const vector<Berkas>& daftar)
{
    ofstream keluar(namaFile);         // buka file untuk DITULIS (isi lama diganti)
    if (!keluar) return false;

    for (const Berkas& b : daftar) {
        keluar << b.id        << ','
               << b.kategori  << ','
               << b.semester  << ','
               << b.namaMK    << ','
               << b.jenis     << ','
               << b.minggu    << ','
               << b.subJenis  << ','
               << b.subFolder << ','
               << b.namaFile  << '\n';
    }
    return keluar.good();              // true kalau semua tertulis dengan baik
}


// ====================================================================
// 3. salinFile
//    Menyalin isi file "asal" ke file "tujuan" dengan ifstream + ofstream.
//    Mode biner (ios::binary) supaya semua jenis file (pdf, jpg, mp4, dll)
//    tersalin utuh. false jika gagal.
// ====================================================================
bool salinFile(const string& asal, const string& tujuan)
{
    ifstream masuk(asal, ios::binary);     // buka file asal untuk dibaca
    if (!masuk) return false;

    ofstream keluar(tujuan, ios::binary);  // buat file tujuan
    if (!keluar) return false;

    keluar << masuk.rdbuf();               // salin seluruh isi sekaligus
    return keluar.good();
}


// ====================================================================
// 4. tambahBerkas   (FITUR: Tambah Berkas)
//    Langkah: susun lokasi -> buat folder tujuan -> salin file ->
//    beri id baru -> tambahkan ke vector.
//    Mengembalikan id baru, atau -1 jika gagal.
//    (Pemeriksaan isian dan nama kembar sudah dilakukan validasiBerkas()
//     milik Anggota 3 SEBELUM fungsi ini dipanggil.)
// ====================================================================
int tambahBerkas(vector<Berkas>& daftar, Berkas b,
                 const string& pathAsli, const string& folderUtama)
{
    // 1) Susun lokasi, contoh:
    //    "Kuliah/Semester 1/Dasar Pemrograman/Tugas/Minggu 3/Soal/latihan.pdf"
    string lokasi = buatLokasiBerkas(b);

    // 2) Ambil bagian foldernya saja (buang nama file di ujung)
    string lokasiFolder = lokasi.substr(0, lokasi.find_last_of('/'));

    // 3) Buat folder tujuan (bertingkat sekaligus) bila belum ada.
    //    QDir().mkpath membuat semua folder di jalurnya.
    QString folderTujuan = QString::fromStdString(folderUtama + "/" + lokasiFolder);
    if (!QDir().mkpath(folderTujuan)) return -1;

    // 4) Salin file dari tempat asalnya ke folder tujuan
    string pathTujuan = folderUtama + "/" + lokasi;
    if (!salinFile(pathAsli, pathTujuan)) {
        QFile::remove(QString::fromStdString(pathTujuan));  // bersihkan sisa file setengah jadi
        return -1;
    }

    // 5) Id baru = id terbesar yang ada + 1
    int idTerbesar = 0;
    for (const Berkas& x : daftar) {
        if (x.id > idTerbesar) idTerbesar = x.id;
    }
    b.id = idTerbesar + 1;

    // 6) Tambahkan ke vector (nanti ditulis ke berkas.csv oleh simpanDataBerkas)
    daftar.push_back(b);
    return b.id;
}


// ====================================================================
// 5. hapusBerkas   (FITUR: Hapus Berkas)
//    Mencari berkas berdasarkan id, menghapus salinan file di folder
//    BerkasKu, lalu menghapus datanya dari vector.
//    false jika id tidak ditemukan. (File asli di luar aplikasi aman.)
// ====================================================================
bool hapusBerkas(vector<Berkas>& daftar, int id, const string& folderUtama)
{
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id == id) {
            // Hapus salinan file. Kalau filenya sudah hilang duluan,
            // tidak masalah: datanya tetap dihapus.
            string lokasi = folderUtama + "/" + buatLokasiBerkas(daftar[i]);
            QFile::remove(QString::fromStdString(lokasi));

            // Hapus data dari vector
            daftar.erase(daftar.begin() + i);
            return true;
        }
    }
    return false;                      // id tidak ditemukan
}


// ====================================================================
// 6. cekBerkasHilang   (FITUR: Cek Berkas Hilang)
//    Memeriksa semua berkas satu per satu: apakah file-nya masih ada
//    di folder BerkasKu? Mengembalikan id berkas yang file-nya hilang.
// ====================================================================
vector<int> cekBerkasHilang(const vector<Berkas>& daftar, const string& folderUtama)
{
    vector<int> hilang;
    for (const Berkas& b : daftar) {
        string lokasi = folderUtama + "/" + buatLokasiBerkas(b);
        if (!QFile::exists(QString::fromStdString(lokasi))) {
            hilang.push_back(b.id);    // file tidak ada -> catat id-nya
        }
    }
    return hilang;
}
