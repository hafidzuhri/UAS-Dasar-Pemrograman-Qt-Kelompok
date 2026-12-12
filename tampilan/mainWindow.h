/*
 * ====================================================================
 *  FILE  : tampilan/mainWindow.h
 *  TUGAS : ANGGOTA 2
 * ====================================================================
 *  Deklarasi kelas MainWindow (jendela utama aplikasi).
 *  Isi kelasnya ada di mainWindow.cpp.
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <string>
#include <vector>
#include "data.h"
using namespace std;

// "Forward declaration": cukup memberi tahu compiler bahwa kelas-kelas
// ini ada. Header lengkapnya di-include di mainWindow.cpp.
class QTreeWidget;
class QTreeWidgetItem;
class QPushButton;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT    // wajib ada agar kelas ini bisa memakai signal-slot Qt

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:  // "slot" = fungsi yang dijalankan saat ada kejadian (klik, dll)
    void tambahBerkasKlik();        // tombol Tambah Berkas
    void bukaBerkasKlik();          // tombol Buka
    void hapusBerkasKlik();         // tombol Hapus
    void periksaBerkasKlik();       // tombol Periksa Berkas
    void kelolaMKKlik();            // tombol Kelola Mata Kuliah
    void itemDiKlikDua(QTreeWidgetItem* item, int kolom);   // klik dua kali

private:
    void bangunTampilan();          // membangun ulang tampilan folder dari data

    // ----- widget (nama sesuai 9.2 proposal) -----
    QTreeWidget* twBerkas;
    QPushButton* btnTambah;
    QPushButton* btnBuka;
    QPushButton* btnHapus;
    QPushButton* btnPeriksa;
    QPushButton* btnKelolaMK;
    QLabel*      lblStatus;

    // ----- data aplikasi -----
    vector<Berkas>     daftarBerkas;   // isi berkas.csv
    vector<MataKuliah> daftarMatkul;   // isi matkul.csv
    vector<int>        idHilang;       // id berkas yang filenya hilang

    // ----- lokasi folder dan file data -----
    string folderUtama;   // folder BerkasKu
    string csvBerkas;     // lokasi berkas.csv
    string csvMatkul;     // lokasi matkul.csv
};

#endif
