/*
 * ====================================================================
 *  FILE  : logika/logika.h
 *  TUGAS : ANGGOTA 3 (daftar fungsi; dipakai juga oleh Anggota 1 dan 2)
 * ====================================================================
 *  "Daftar isi" fungsi yang ada di lokasi.cpp, validasi.cpp, dan
 *  matkul.cpp. Karena logika/ cuma punya 3 file .cpp, semua
 *  deklarasinya dikumpulkan di satu header ini.
 *  (Hanya 6 fungsi proposal milik Anggota 3, tidak ada fungsi tambahan.)
 */

#ifndef LOGIKA_H
#define LOGIKA_H

#include <string>
#include <vector>
#include "data.h"
using namespace std;

// ---------- lokasi.cpp ----------
// Menyusun lokasi berkas (path relatif terhadap folder BerkasKu).
string buatLokasiBerkas(const Berkas& b);

// ---------- validasi.cpp ----------
// Memeriksa isian berkas. true jika valid; jika tidak, 'pesan' diisi alasannya.
bool validasiBerkas(const Berkas& b, const string& pathAsli,
                    const string& folderUtama, string& pesan);

// ---------- matkul.cpp ----------
bool muatDataMatkul(const string& namaFile, vector<MataKuliah>& daftar);
bool simpanDataMatkul(const string& namaFile, const vector<MataKuliah>& daftar);
bool tambahMatkul(vector<MataKuliah>& daftar, const MataKuliah& mk);
bool hapusMatkul(vector<MataKuliah>& daftar, const string& kode);

#endif
