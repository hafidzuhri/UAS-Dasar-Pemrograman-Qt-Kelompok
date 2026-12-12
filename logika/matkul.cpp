/*
 * ====================================================================
 *  FILE  : logika/matkul.cpp
 *  TUGAS : ANGGOTA 3
 * ====================================================================
 *  Fitur Kelola Mata Kuliah. Berisi 4 fungsi:
 *    1. muatDataMatkul    (baca matkul.csv)
 *    2. simpanDataMatkul  (tulis matkul.csv)
 *    3. tambahMatkul
 *    4. hapusMatkul
 *  Dipanggil dari dialogMatkul.cpp (Anggota 2) dan mainWindow.cpp.
 */

#include <fstream>
#include <sstream>
#include "logika.h"


// ====================================================================
// muatDataMatkul
//   Membaca matkul.csv ke vector<MataKuliah>.
//   Format satu baris:  kode,nama,semester     contoh: DP123,Dasar Pemrograman,1
//   false jika matkul.csv belum ada. Baris rusak dilewati.
// ====================================================================
bool muatDataMatkul(const string& namaFile, vector<MataKuliah>& daftar)
{
    ifstream masuk(namaFile);
    if (!masuk) return false;

    daftar.clear();

    string baris;
    while (getline(masuk, baris)) {
        if (!baris.empty() && baris.back() == '\r') baris.pop_back();

        // Pecah per koma menjadi 3 bagian
        stringstream ss(baris);
        string bagian[3];
        int jumlah = 0;
        while (jumlah < 3 && getline(ss, bagian[jumlah], ',')) {
            jumlah++;
        }
        if (jumlah < 3) continue;          // baris rusak, lewati

        try {
            MataKuliah mk;
            mk.kode     = bagian[0];
            mk.nama     = bagian[1];
            mk.semester = stoi(bagian[2]);
            daftar.push_back(mk);
        } catch (...) {
            continue;                      // semester bukan angka, lewati
        }
    }
    return true;
}


// ====================================================================
// simpanDataMatkul
//   Menulis seluruh isi vector mata kuliah ke matkul.csv.
// ====================================================================
bool simpanDataMatkul(const string& namaFile, const vector<MataKuliah>& daftar)
{
    ofstream keluar(namaFile);
    if (!keluar) return false;

    for (const MataKuliah& mk : daftar) {
        keluar << mk.kode << ',' << mk.nama << ',' << mk.semester << '\n';
    }
    return keluar.good();
}


// ====================================================================
// tambahMatkul   (FITUR: Kelola Mata Kuliah - tombol Tambah)
//   Menambah mata kuliah jika: kode unik (belum dipakai), kode dan nama
//   tidak kosong, tidak mengandung karakter terlarang, semester 1-8.
//   false jika gagal.
// ====================================================================
bool tambahMatkul(vector<MataKuliah>& daftar, const MataKuliah& mk)
{
    // Kode dan nama tidak boleh kosong / hanya spasi
    if (mk.kode.find_first_not_of(' ') == string::npos) return false;
    if (mk.nama.find_first_not_of(' ') == string::npos) return false;

    // Tidak boleh mengandung karakter terlarang (nama dipakai sebagai nama folder).
    // Koma juga dilarang karena koma adalah pemisah kolom di matkul.csv.
    const string terlarang = "\\/:*?\"<>|,";
    if (mk.kode.find_first_of(terlarang) != string::npos) return false;
    if (mk.nama.find_first_of(terlarang) != string::npos) return false;

    // Semester harus 1 sampai 8
    if (mk.semester < 1 || mk.semester > 8) return false;

    // Kode harus unik: cek satu per satu apakah sudah ada yang sama
    for (const MataKuliah& m : daftar) {
        if (m.kode == mk.kode) return false;
    }

    daftar.push_back(mk);
    return true;
}


// ====================================================================
// hapusMatkul   (FITUR: Kelola Mata Kuliah - tombol Hapus)
//   Menghapus mata kuliah dari daftar pilihan berdasarkan kode.
//   Berkas yang sudah tersimpan TIDAK ikut terhapus.
//   false jika kode tidak ditemukan.
// ====================================================================
bool hapusMatkul(vector<MataKuliah>& daftar, const string& kode)
{
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].kode == kode) {
            daftar.erase(daftar.begin() + i);
            return true;
        }
    }
    return false;
}
