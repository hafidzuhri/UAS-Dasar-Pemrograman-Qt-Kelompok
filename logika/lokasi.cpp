/*
 * ====================================================================
 *  FILE  : logika/lokasi.cpp
 *  TUGAS : ANGGOTA 3
 * ====================================================================
 *  Berisi fungsi buatLokasiBerkas().
 *
 *  Apa itu "lokasi berkas"? Alamat file DI DALAM folder BerkasKu
 *  (path relatif). Alamat lengkapnya = folder BerkasKu + "/" + lokasi.
 *  Contoh lokasi:
 *    Kuliah/Semester 1/Dasar Pemrograman/Tugas/Minggu 3/Soal/latihan_struct.pdf
 *    Berkas/KTM/ktm-depan.jpg
 *    Sertifikat/SeminarAI 2026/sertifikat_seminar.pdf
 */

#include "logika.h"

string buatLokasiBerkas(const Berkas& b)
{
    // string tidak bisa dipakai langsung di switch, jadi kategori
    // diubah dulu menjadi angka kode: 1 = Kuliah, 2 = Berkas, 3 = Sertifikat
    int kode = 0;
    if      (b.kategori == "Kuliah")     kode = 1;
    else if (b.kategori == "Berkas")     kode = 2;
    else if (b.kategori == "Sertifikat") kode = 3;

    string lokasi;
    switch (kode) {
    case 1:   // ---- Kuliah ----
        // Kuliah/Semester N/NamaMK/Jenis/Minggu M
        lokasi = "Kuliah/Semester " + to_string(b.semester)
               + "/" + b.namaMK
               + "/" + b.jenis
               + "/Minggu " + to_string(b.minggu);
        // Khusus Tugas ada tambahan folder Soal / Jawaban
        if (b.jenis == "Tugas") {
            lokasi += "/" + b.subJenis;
        }
        lokasi += "/" + b.namaFile;
        break;

    case 2:   // ---- Berkas (KTM, CV, dll) ----
        lokasi = "Berkas/" + b.subFolder + "/" + b.namaFile;
        break;

    case 3:   // ---- Sertifikat ----
        lokasi = "Sertifikat/" + b.subFolder + "/" + b.namaFile;
        break;

    default:  // kategori tidak dikenal: kembalikan nama file saja
        lokasi = b.namaFile;
        break;
    }
    return lokasi;
}
