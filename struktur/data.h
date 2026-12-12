/*
 * ====================================================================
 *  FILE  : struktur/data.h
 *  TUGAS : SEMUA ANGGOTA (file bersama, jangan diubah sendiri-sendiri.
 *          Kalau ada atribut yang mau ditambah, kabari anggota lain dulu)
 * ====================================================================
 *  Isi file ini: dua struct yang dipakai di seluruh aplikasi.
 *  (sesuai bagian 5.1 proposal)
 */

#ifndef DATA_H      // "include guard": mencegah file ini terbaca dua kali
#define DATA_H      // oleh compiler kalau di-include dari banyak file

#include <string>
using namespace std;

// ---------------------------------------------------------------
// struct Berkas : menyimpan data SATU berkas yang dikelola aplikasi.
// Satu objek Berkas = satu baris di berkas.csv.
// ---------------------------------------------------------------
struct Berkas {
    int    id;          // nomor id berkas (id terbesar + 1 saat tambah)
    string kategori;    // "Kuliah", "Berkas", atau "Sertifikat"
    int    semester;    // 1-8 untuk kategori Kuliah, selain itu 0
    string namaMK;      // nama mata kuliah (kategori Kuliah), selain itu "-"
    string jenis;       // "Materi" atau "Tugas" (kategori Kuliah), selain itu "-"
    int    minggu;      // minggu ke-1 sampai 16 (kategori Kuliah), selain itu 0
    string subJenis;    // "Soal" atau "Jawaban" (jenis Tugas), selain itu "-"
    string subFolder;   // sub-kategori (Berkas) / nama kegiatan (Sertifikat),
                        // "-" untuk Kuliah
    string namaFile;    // nama file di folder BerkasKu (beserta ekstensi)
};

// ---------------------------------------------------------------
// struct MataKuliah : menyimpan satu mata kuliah.
// Satu objek MataKuliah = satu baris di matkul.csv.
// ---------------------------------------------------------------
struct MataKuliah {
    string kode;        // kode unik, misalnya "DP123"
    string nama;        // nama mata kuliah (dipakai sebagai nama folder)
    int    semester;    // semester tempat mata kuliah diambil
};

#endif
