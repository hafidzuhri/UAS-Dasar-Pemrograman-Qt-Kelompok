/*
 * ====================================================================
 *  FILE  : logika/validasi.cpp
 *  TUGAS : ANGGOTA 3
 * ====================================================================
 *  Berisi fungsi validasiBerkas().
 *  Dipanggil saat tombol Simpan di form Tambah Berkas ditekan
 *  (dialogBerkas.cpp, milik Anggota 2), SEBELUM tambahBerkas() milik
 *  Anggota 1 dijalankan.
 */

#include <QString>
#include <QFile>        // QFile::exists
#include <QFileInfo>    // QFileInfo::isFile
#include "logika.h"


// ====================================================================
// validasiBerkas
//   Memeriksa: file asal ada, nama file tidak kosong dan bebas karakter
//   terlarang, kategori terisi sesuai tempatnya, dan nama file belum
//   dipakai di folder tujuan.
//   Mengembalikan true jika valid. Jika tidak valid, 'pesan' diisi
//   alasannya (pesan ini ditampilkan di lblError pada form).
// ====================================================================
bool validasiBerkas(const Berkas& b, const string& pathAsli,
                    const string& folderUtama, string& pesan)
{
    // Karakter yang dilarang di nama file/folder. Koma juga dilarang karena
    // koma dipakai sebagai pemisah kolom di berkas.csv.
    const string terlarang = "\\/:*?\"<>|,";

    // ---- 1) File asal harus ada dan benar-benar sebuah file ----
    if (pathAsli.empty()
        || !QFileInfo(QString::fromStdString(pathAsli)).isFile()) {
        pesan = "Pilih file yang akan disimpan (file asal tidak ditemukan).";
        return false;
    }

    // ---- 2) Kategori harus salah satu dari tiga pilihan ----
    if (b.kategori != "Kuliah" && b.kategori != "Berkas" && b.kategori != "Sertifikat") {
        pesan = "Kategori harus Kuliah, Berkas, atau Sertifikat.";
        return false;
    }

    // ---- 3) Nama file: tidak kosong, tidak mengandung karakter terlarang ----
    if (b.namaFile.empty() || b.namaFile.find_first_not_of(' ') == string::npos) {
        pesan = "Nama file tidak boleh kosong.";
        return false;
    }
    if (b.namaFile.find_first_of(terlarang) != string::npos) {
        pesan = "Nama file tidak boleh mengandung karakter \\ / : * ? \" < > | atau koma.";
        return false;
    }

    // ---- 4) Isian khusus sesuai kategori ----
    if (b.kategori == "Kuliah") {
        if (b.semester < 1 || b.semester > 8) {
            pesan = "Semester harus 1 sampai 8.";
            return false;
        }
        if (b.namaMK.empty() || b.namaMK == "-") {
            pesan = "Pilih mata kuliah (tambahkan dulu lewat Kelola Mata Kuliah jika belum ada).";
            return false;
        }
        if (b.jenis != "Materi" && b.jenis != "Tugas") {
            pesan = "Jenis harus Materi atau Tugas.";
            return false;
        }
        if (b.minggu < 1 || b.minggu > 16) {
            pesan = "Minggu harus 1 sampai 16.";
            return false;
        }
        // Soal/Jawaban hanya dipakai jika jenisnya Tugas
        if (b.jenis == "Tugas" && b.subJenis != "Soal" && b.subJenis != "Jawaban") {
            pesan = "Untuk Tugas, pilih Soal atau Jawaban.";
            return false;
        }
    } else {
        // Kategori Berkas / Sertifikat: sub-kategori atau nama kegiatan wajib diisi
        if (b.subFolder.empty() || b.subFolder == "-"
            || b.subFolder.find_first_not_of(' ') == string::npos) {
            pesan = (b.kategori == "Berkas")
                        ? "Sub-kategori tidak boleh kosong."
                        : "Nama kegiatan tidak boleh kosong.";
            return false;
        }
        if (b.subFolder.find_first_of(terlarang) != string::npos) {
            pesan = "Isian tidak boleh mengandung karakter \\ / : * ? \" < > | atau koma.";
            return false;
        }
    }

    // ---- 5) Nama file belum terpakai di folder tujuan ----
    // Kalau file dengan lokasi yang sama sudah ada, berarti nama kembar.
    string tujuan = folderUtama + "/" + buatLokasiBerkas(b);
    if (QFile::exists(QString::fromStdString(tujuan))) {
        pesan = "Nama file sudah dipakai di folder tujuan. Silakan ganti nama file.";
        return false;
    }

    // Semua pemeriksaan lolos
    pesan.clear();
    return true;
}
