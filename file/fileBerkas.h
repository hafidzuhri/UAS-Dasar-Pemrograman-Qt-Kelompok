/*
 * ====================================================================
 *  FILE  : file/fileBerkas.h
 *  TUGAS : ANGGOTA 1
 * ====================================================================
 *  Header = "daftar isi" fungsi. File lain (misalnya mainWindow.cpp)
 *  cukup menulis  #include "fileBerkas.h"  untuk bisa memakai fungsi
 *  di bawah ini. Isi fungsinya ada di fileBerkas.cpp.
 */

#ifndef FILEBERKAS_H
#define FILEBERKAS_H

#include <string>
#include <vector>
#include "data.h"
using namespace std;

// Membaca berkas.csv ke vector. false jika berkas.csv belum ada.
bool muatDataBerkas(const string& namaFile, vector<Berkas>& daftar);

// Menulis seluruh isi vector ke berkas.csv.
bool simpanDataBerkas(const string& namaFile, const vector<Berkas>& daftar);

// Menyalin file (asal -> tujuan). false jika gagal.
bool salinFile(const string& asal, const string& tujuan);

// Membuat folder tujuan, menyalin file, memberi id baru, menambah ke vector.
// Mengembalikan id baru, atau -1 jika gagal.
int tambahBerkas(vector<Berkas>& daftar, Berkas b,
                 const string& pathAsli, const string& folderUtama);

// Menghapus salinan file dan data berkas (berdasarkan id). false jika id tidak ada.
bool hapusBerkas(vector<Berkas>& daftar, int id, const string& folderUtama);

// Mengembalikan daftar id berkas yang filenya sudah tidak ada di folder BerkasKu.
vector<int> cekBerkasHilang(const vector<Berkas>& daftar, const string& folderUtama);

#endif
