/*
 * ====================================================================
 *  FILE  : tampilan/dialogMatkul.h
 *  TUGAS : ANGGOTA 2
 * ====================================================================
 *  Deklarasi kelas DialogMatkul: form untuk menambah dan menghapus mata kuliah.
 */

#ifndef DIALOGMATKUL_H
#define DIALOGMATKUL_H

#include <QDialog>
#include <string>
#include <vector>
#include "data.h"
using namespace std;

class QTableWidget;
class QLineEdit;
class QSpinBox;
class QPushButton;

class DialogMatkul : public QDialog
{
    Q_OBJECT

public:
    // daftar     : vector mata kuliah milik MainWindow (diubah langsung di sini)
    // fileMatkul : lokasi matkul.csv (untuk menyimpan saat dialog ditutup)
    DialogMatkul(vector<MataKuliah>& daftar, const string& fileMatkul,
                 QWidget* parent = nullptr);

    void done(int hasil) override;      // dipanggil saat dialog ditutup (tombol Tutup atau tanda X)

private slots:
    void tambahKlik();                  // tombol Tambah
    void hapusKlik();                   // tombol Hapus

private:
    void isiTabel();                    // menampilkan isi vector ke tabel

    vector<MataKuliah>& daftar;
    string fileMatkul;

    // ----- widget (nama sesuai 9.2 proposal) -----
    QTableWidget* tblMatkul;
    QLineEdit*    txtKode;
    QLineEdit*    txtNamaMK;
    QSpinBox*     spnSemester;
    QPushButton*  btnTambahMK;
    QPushButton*  btnHapusMK;
    QPushButton*  btnTutup;
};

#endif
