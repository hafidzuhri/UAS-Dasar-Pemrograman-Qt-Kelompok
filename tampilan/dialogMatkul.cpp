
/*
 * ====================================================================
 *  FILE  : tampilan/dialogMatkul.cpp
 *  TUGAS : ANGGOTA 2  (form kelola mata kuliah)
 * ====================================================================
 *  Form ini hanya TAMPILAN. Logika tambah/hapus dikerjakan fungsi
 *  buatan Anggota 3 (logika/matkul.cpp):
 *    tambahMatkul, hapusMatkul, simpanDataMatkul
 */

#include "dialogMatkul.h"

#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMessageBox>

#include "logika.h"


// ====================================================================
// Konstruktor: membuat tabel, isian, dan tombol
// ====================================================================
DialogMatkul::DialogMatkul(vector<MataKuliah>& daftar, const string& fileMatkul,
                           QWidget* parent)
    : QDialog(parent), daftar(daftar), fileMatkul(fileMatkul)
{
    setWindowTitle("Kelola Mata Kuliah");
    resize(520, 420);

    // ---------- Tabel daftar mata kuliah ----------
    tblMatkul = new QTableWidget;
    tblMatkul->setColumnCount(3);
    tblMatkul->setHorizontalHeaderLabels({"Kode", "Nama Mata Kuliah", "Semester"});
    tblMatkul->horizontalHeader()->setStretchLastSection(true);
    tblMatkul->setSelectionBehavior(QAbstractItemView::SelectRows);   // pilih satu baris penuh
    tblMatkul->setSelectionMode(QAbstractItemView::SingleSelection);
    tblMatkul->setEditTriggers(QAbstractItemView::NoEditTriggers);    // tabel tidak bisa diketik langsung

    // ---------- Isian mata kuliah baru ----------
    txtKode = new QLineEdit;
    txtKode->setPlaceholderText("Kode, mis. DP123");
    txtNamaMK = new QLineEdit;
    txtNamaMK->setPlaceholderText("Nama mata kuliah");
    spnSemester = new QSpinBox;
    spnSemester->setRange(1, 8);
    spnSemester->setPrefix("Semester ");

    btnTambahMK = new QPushButton("Tambah");
    btnHapusMK  = new QPushButton("Hapus");
    btnTutup    = new QPushButton("Tutup");
    btnHapusMK->setAutoDefault(false);
    btnTutup->setAutoDefault(false);
    btnTambahMK->setDefault(true);             // Enter di kotak isian = tombol Tambah

    // ---------- Tata letak ----------
    QHBoxLayout* barisIsian = new QHBoxLayout;
    barisIsian->addWidget(txtKode);
    barisIsian->addWidget(txtNamaMK, 1);
    barisIsian->addWidget(spnSemester);
    barisIsian->addWidget(btnTambahMK);

    QHBoxLayout* barisBawah = new QHBoxLayout;
    barisBawah->addWidget(btnHapusMK);
    barisBawah->addStretch();
    barisBawah->addWidget(btnTutup);

    QVBoxLayout* susunan = new QVBoxLayout(this);
    susunan->addWidget(tblMatkul);
    susunan->addLayout(barisIsian);
    susunan->addLayout(barisBawah);

    // ---------- Menghubungkan tombol ----------
    connect(btnTambahMK, &QPushButton::clicked, this, &DialogMatkul::tambahKlik);
    connect(btnHapusMK,  &QPushButton::clicked, this, &DialogMatkul::hapusKlik);
    connect(btnTutup,    &QPushButton::clicked, this, &QDialog::accept);   // accept -> done() -> simpan

    isiTabel();      // tampilkan data yang sudah ada
}


// ====================================================================
// isiTabel: menampilkan isi vector daftar ke tblMatkul
// ====================================================================
void DialogMatkul::isiTabel()
{
    tblMatkul->setRowCount(static_cast<int>(daftar.size()));
    for (size_t i = 0; i < daftar.size(); i++) {
        int baris = static_cast<int>(i);
        tblMatkul->setItem(baris, 0, new QTableWidgetItem(QString::fromStdString(daftar[i].kode)));
        tblMatkul->setItem(baris, 1, new QTableWidgetItem(QString::fromStdString(daftar[i].nama)));
        tblMatkul->setItem(baris, 2, new QTableWidgetItem(QString::number(daftar[i].semester)));
    }
}


// ====================================================================
// btnTambahMK: tambahMatkul() (Anggota 3), lalu perbarui tabel
// ====================================================================
void DialogMatkul::tambahKlik()
{
    MataKuliah mk;
    mk.kode     = txtKode->text().trimmed().toStdString();
    mk.nama     = txtNamaMK->text().trimmed().toStdString();
    mk.semester = spnSemester->value();

    if (!tambahMatkul(daftar, mk)) {
        QMessageBox::warning(this, "Kelola Mata Kuliah",
            "Data tidak valid atau kode sudah ada.\n\n"
            "Kode dan nama tidak boleh kosong atau mengandung karakter \\ / : * ? \" < > | dan koma.");
        return;
    }

    isiTabel();
    txtKode->clear();
    txtNamaMK->clear();
    txtKode->setFocus();
}


// ====================================================================
// btnHapusMK: hapusMatkul() (Anggota 3) untuk baris yang dipilih
// ====================================================================
void DialogMatkul::hapusKlik()
{
    int baris = tblMatkul->currentRow();       // -1 jika belum ada baris terpilih
    if (baris < 0 || baris >= static_cast<int>(daftar.size())) {
        QMessageBox::information(this, "Kelola Mata Kuliah",
                                 "Pilih mata kuliah yang akan dihapus.");
        return;
    }

    string kode = tblMatkul->item(baris, 0)->text().toStdString();
    hapusMatkul(daftar, kode);
    isiTabel();
}


// ====================================================================
// done: dijalankan setiap dialog ditutup (tombol Tutup ATAU tanda X).
// Di sini data mata kuliah disimpan ke matkul.csv.
// ====================================================================
void DialogMatkul::done(int hasil)
{
    simpanDataMatkul(fileMatkul, daftar);      // fungsi Anggota 3
    QDialog::done(hasil);                      // lanjutkan penutupan seperti biasa
}
