/*
 * ====================================================================
 *  FILE  : tampilan/dialogBerkas.h
 *  TUGAS : ANGGOTA 2
 * ====================================================================
 *  Deklarasi kelas DialogBerkas: form (kotak pop-up) untuk menambah berkas.
 */

#ifndef DIALOGBERKAS_H
#define DIALOGBERKAS_H

#include <QDialog>
#include <string>
#include <vector>
#include "data.h"
using namespace std;

class QLineEdit;
class QComboBox;
class QSpinBox;
class QLabel;
class QPushButton;

class DialogBerkas : public QDialog
{
    Q_OBJECT

public:
    // matkul      : daftar mata kuliah (untuk isi pilihan cmbMK)
    // folderUtama : folder BerkasKu (untuk cek nama kembar di validasiBerkas)
    DialogBerkas(const vector<MataKuliah>& matkul, const string& folderUtama,
                 QWidget* parent = nullptr);

    Berkas ambilBerkas() const;     // mengambil isian form sebagai struct Berkas
    string pathAsli() const;        // lokasi file yang dipilih pengguna

private slots:
    void pilihFile();               // tombol Pilih...
    void simpan();                  // tombol Simpan
    void kategoriBerubah();         // pilihan kategori berubah
    void semesterBerubah();         // pilihan semester berubah
    void jenisBerubah();            // pilihan jenis (Materi/Tugas) berubah
    void perbaruiLokasi();          // memperbarui lblLokasi

private:
    const vector<MataKuliah>& daftarMatkul;
    string folderUtama;

    // ----- widget (nama sesuai 9.2 proposal) -----
    QLineEdit*   txtFile;
    QLineEdit*   txtSubFolder;
    QLineEdit*   txtNamaFile;
    QComboBox*   cmbKategori;
    QComboBox*   cmbSemester;
    QComboBox*   cmbMK;
    QComboBox*   cmbJenis;
    QComboBox*   cmbSubJenis;
    QSpinBox*    spnMinggu;
    QLabel*      lblSubFolder;      // tulisan di samping txtSubFolder (berubah sesuai kategori)
    QLabel*      lblEkstensi;
    QLabel*      lblLokasi;
    QLabel*      lblError;
    QPushButton* btnPilihFile;
    QPushButton* btnSimpan;
    QPushButton* btnBatal;
};

#endif
