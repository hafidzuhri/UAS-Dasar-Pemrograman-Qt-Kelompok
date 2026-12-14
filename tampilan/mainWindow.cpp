/*
 * ====================================================================
 *  FILE  : tampilan/mainWindow.cpp
 *  TUGAS : ANGGOTA 2  (jendela utama, tampilan folder, tombol, pop-up)
 * ====================================================================
 *  Jendela utama berisi: deretan tombol, tampilan folder (QTreeWidget),
 *  dan label status.
 *
 *  File ini MEMANGGIL fungsi buatan anggota lain:
 *    - Anggota 1 (file/fileBerkas.h): muatDataBerkas, simpanDataBerkas,
 *      tambahBerkas, hapusBerkas, cekBerkasHilang
 *    - Anggota 3 (logika/logika.h): buatLokasiBerkas, muatDataMatkul
 */

#include "mainWindow.h"

#include <QTreeWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>          // pop-up (konfirmasi, pesan kesalahan, sukses)
#include <QDir>
#include <QFile>
#include <QCoreApplication>
#include <QDesktopServices>     // membuka file dengan aplikasi bawaan komputer
#include <QUrl>
#include <QStyle>
#include <QBrush>
#include <algorithm>            // std::find

#include "fileBerkas.h"
#include "logika.h"
#include "dialogBerkas.h"
#include "dialogMatkul.h"


// Setiap item di tampilan folder bisa membawa "data tersembunyi".
// Untuk FILE kita simpan id berkasnya di sini; untuk FOLDER dibiarkan kosong.
// Jadi: item punya id = file, item tanpa id = folder.
static const int PERAN_ID = Qt::UserRole;


// ====================================================================
// Konstruktor: dijalankan SEKALI saat aplikasi dibuka.
// Urutannya sesuai Diagram 7.1 di proposal.
// ====================================================================
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("BerkasKu - Pengelola Berkas Kuliah");
    resize(820, 560);

    // ---------- Tentukan lokasi folder BerkasKu dan file CSV ----------
    // Semuanya diletakkan di folder tempat program berada.
    QString basis = QCoreApplication::applicationDirPath();
    folderUtama = (basis + "/BerkasKu").toStdString();
    csvBerkas   = (basis + "/berkas.csv").toStdString();
    csvMatkul   = (basis + "/matkul.csv").toStdString();

    // ---------- Membuat widget ----------
    btnTambah   = new QPushButton("Tambah Berkas");
    btnBuka     = new QPushButton("Buka");
    btnHapus    = new QPushButton("Hapus");
    btnPeriksa  = new QPushButton("Periksa Berkas");
    btnKelolaMK = new QPushButton("Kelola Mata Kuliah");

    twBerkas = new QTreeWidget;
    twBerkas->setHeaderLabel("Folder BerkasKu");

    lblStatus = new QLabel;

    // ---------- Menyusun tata letak (layout) ----------
    // Baris tombol di atas (susunan mendatar)
    QHBoxLayout* barisTombol = new QHBoxLayout;
    barisTombol->addWidget(btnTambah);
    barisTombol->addWidget(btnBuka);
    barisTombol->addWidget(btnHapus);
    barisTombol->addWidget(btnPeriksa);
    barisTombol->addStretch();                 // dorong tombol ke kiri
    barisTombol->addWidget(btnKelolaMK);

    // Susunan menurun: tombol -> tampilan folder -> status
    QVBoxLayout* susunan = new QVBoxLayout;
    susunan->addLayout(barisTombol);
    susunan->addWidget(twBerkas);
    susunan->addWidget(lblStatus);

    QWidget* pusat = new QWidget;
    pusat->setLayout(susunan);
    setCentralWidget(pusat);

    // ---------- Menghubungkan tombol dengan fungsinya (signal-slot) ----------
    connect(btnTambah,   &QPushButton::clicked, this, &MainWindow::tambahBerkasKlik);
    connect(btnBuka,     &QPushButton::clicked, this, &MainWindow::bukaBerkasKlik);
    connect(btnHapus,    &QPushButton::clicked, this, &MainWindow::hapusBerkasKlik);
    connect(btnPeriksa,  &QPushButton::clicked, this, &MainWindow::periksaBerkasKlik);
    connect(btnKelolaMK, &QPushButton::clicked, this, &MainWindow::kelolaMKKlik);
    connect(twBerkas, &QTreeWidget::itemDoubleClicked, this, &MainWindow::itemDiKlikDua);

    // ---------- Langkah saat aplikasi dibuka (Diagram 7.1) ----------
    QDir().mkpath(QString::fromStdString(folderUtama));  // 1) buat folder BerkasKu bila belum ada
    muatDataMatkul(csvMatkul, daftarMatkul);             // 2) muat mata kuliah (kalau CSV belum ada = kosong)
    muatDataBerkas(csvBerkas, daftarBerkas);             // 3) muat berkas      (kalau CSV belum ada = kosong)
    idHilang = cekBerkasHilang(daftarBerkas, folderUtama);  // 4) cek berkas hilang
    bangunTampilan();                                    // 5) bangun tampilan folder
}


// ====================================================================
// bangunTampilan (FITUR: Tampilan Folder, Diagram 7.4)
//   Untuk setiap berkas: ambil lokasinya, pecah per '/', lalu buat
//   folder bertingkat (kalau belum ada) dan terakhir node file.
// ====================================================================
void MainWindow::bangunTampilan()
{
    twBerkas->clear();                         // kosongkan tampilan lama

    QIcon ikonFolder = style()->standardIcon(QStyle::SP_DirIcon);
    QIcon ikonFile   = style()->standardIcon(QStyle::SP_FileIcon);

    for (const Berkas& b : daftarBerkas) {
        // Contoh lokasi: "Kuliah/Semester 1/Dasar Pemrograman/Tugas/Minggu 3/Soal/latihan.pdf"
        // Dipecah per '/' menjadi: ["Kuliah", "Semester 1", ..., "latihan.pdf"]
        QStringList bagian = QString::fromStdString(buatLokasiBerkas(b)).split('/');

        // ---- Telusuri / buat folder satu per satu (semua bagian kecuali yang terakhir) ----
        QTreeWidgetItem* induk = nullptr;      // nullptr = masih di tingkat paling atas
        for (int j = 0; j < bagian.size() - 1; j++) {

            // Cari: apakah folder dengan nama ini sudah ada di tingkat ini?
            QTreeWidgetItem* ditemukan = nullptr;
            int jumlahAnak = induk ? induk->childCount() : twBerkas->topLevelItemCount();
            for (int k = 0; k < jumlahAnak; k++) {
                QTreeWidgetItem* anak = induk ? induk->child(k) : twBerkas->topLevelItem(k);
                bool adalahFolder = !anak->data(0, PERAN_ID).isValid();
                if (adalahFolder && anak->text(0) == bagian[j]) {
                    ditemukan = anak;
                    break;
                }
            }

            // Belum ada -> buat folder baru
            if (!ditemukan) {
                ditemukan = induk ? new QTreeWidgetItem(induk)
                                  : new QTreeWidgetItem(twBerkas);
                ditemukan->setText(0, bagian[j]);
                ditemukan->setIcon(0, ikonFolder);
            }
            induk = ditemukan;                 // turun satu tingkat
        }

        // ---- Buat node file di folder terakhir ----
        QTreeWidgetItem* node = induk ? new QTreeWidgetItem(induk)
                                      : new QTreeWidgetItem(twBerkas);
        node->setText(0, bagian.last());
        node->setIcon(0, ikonFile);
        node->setData(0, PERAN_ID, b.id);      // simpan id berkas di item ini

        // ---- Tandai jika file hilang: abu-abu + tulisan "(hilang)" ----
        if (std::find(idHilang.begin(), idHilang.end(), b.id) != idHilang.end()) {
            node->setText(0, bagian.last() + " (hilang)");
            node->setForeground(0, QBrush(Qt::gray));
        }
    }

    twBerkas->expandAll();                     // buka semua folder agar langsung terlihat

    // Tulis jumlah berkas dan jumlah berkas hilang di label status
    lblStatus->setText(QString("Total berkas: %1   |   Hilang: %2")
                           .arg(static_cast<int>(daftarBerkas.size()))
                           .arg(static_cast<int>(idHilang.size())));
}


// ====================================================================
// btnTambah: buka form DialogBerkas, lalu tambahBerkas() + simpanDataBerkas()
// ====================================================================
void MainWindow::tambahBerkasKlik()
{
    DialogBerkas dialog(daftarMatkul, folderUtama, this);

    // exec() menampilkan form dan MENUNGGU sampai form ditutup.
    // Accepted = pengguna menekan Simpan dan isiannya sudah valid.
    if (dialog.exec() != QDialog::Accepted) return;

    Berkas baru = dialog.ambilBerkas();        // isian dari form
    string asal = dialog.pathAsli();           // lokasi file yang dipilih pengguna

    int idBaru = tambahBerkas(daftarBerkas, baru, asal, folderUtama);   // fungsi Anggota 1
    if (idBaru < 0) {
        QMessageBox::critical(this, "Tambah Berkas", "Gagal menyalin file.");
        return;
    }

    if (!simpanDataBerkas(csvBerkas, daftarBerkas)) {                   // fungsi Anggota 1
        QMessageBox::warning(this, "Tambah Berkas",
                             "Berkas tersalin, tetapi data gagal disimpan ke berkas.csv.");
    }

    idHilang = cekBerkasHilang(daftarBerkas, folderUtama);
    bangunTampilan();
    QMessageBox::information(this, "Tambah Berkas", "Berkas berhasil ditambahkan.");
}


// ====================================================================
// Membuka berkas: tombol Buka atau klik dua kali pada file
// ====================================================================
void MainWindow::bukaBerkasKlik()
{
    // Harus ada file yang dipilih (bukan folder)
    QTreeWidgetItem* item = twBerkas->currentItem();
    if (!item || !item->data(0, PERAN_ID).isValid()) {
        QMessageBox::information(this, "Buka Berkas", "Pilih file terlebih dahulu.");
        return;
    }

    // Cari data berkas di vector berdasarkan id, lalu susun alamat lengkap file
    int id = item->data(0, PERAN_ID).toInt();
    const Berkas* b = nullptr;
    for (const Berkas& x : daftarBerkas) {
        if (x.id == id) { b = &x; break; }
    }
    if (!b) return;
    QString alamat = QString::fromStdString(folderUtama + "/" + buatLokasiBerkas(*b));

    // Cek apakah file masih ada
    if (!QFile::exists(alamat)) {
        QMessageBox::warning(this, "Buka Berkas", "File hilang dari folder BerkasKu.");
        return;
    }

    // Buka dengan aplikasi bawaan komputer (PDF reader, galeri, dll)
    QDesktopServices::openUrl(QUrl::fromLocalFile(alamat));
}

// Klik dua kali pada file = sama dengan memilih file lalu menekan tombol Buka
void MainWindow::itemDiKlikDua(QTreeWidgetItem* item, int)
{
    // Klik dua kali pada FOLDER: biarkan saja (hanya buka/tutup folder)
    if (!item || !item->data(0, PERAN_ID).isValid()) return;
    twBerkas->setCurrentItem(item);
    bukaBerkasKlik();
}


// ====================================================================
// btnHapus: konfirmasi Ya/Tidak, lalu hapusBerkas() + simpanDataBerkas()
// ====================================================================
void MainWindow::hapusBerkasKlik()
{
    QTreeWidgetItem* item = twBerkas->currentItem();
    if (!item || !item->data(0, PERAN_ID).isValid()) {
        QMessageBox::information(this, "Hapus Berkas", "Pilih file terlebih dahulu.");
        return;
    }

    // Cari data berkas di vector berdasarkan id (untuk menampilkan nama file di pop-up)
    int id = item->data(0, PERAN_ID).toInt();
    const Berkas* b = nullptr;
    for (const Berkas& x : daftarBerkas) {
        if (x.id == id) { b = &x; break; }
    }
    if (!b) return;

    // Pop-up konfirmasi Ya / Tidak
    QMessageBox::StandardButton jawab = QMessageBox::question(
        this, "Hapus Berkas",
        QString("Hapus berkas \"%1\"?\n(File asli di luar aplikasi tidak ikut dihapus)")
            .arg(QString::fromStdString(b->namaFile)),
        QMessageBox::Yes | QMessageBox::No);
    if (jawab != QMessageBox::Yes) return;

    hapusBerkas(daftarBerkas, id, folderUtama);       // fungsi Anggota 1
    simpanDataBerkas(csvBerkas, daftarBerkas);        // fungsi Anggota 1

    idHilang = cekBerkasHilang(daftarBerkas, folderUtama);
    bangunTampilan();
}


// ====================================================================
// btnPeriksa: cekBerkasHilang(), tandai berkas hilang, tampilkan hasilnya
// ====================================================================
void MainWindow::periksaBerkasKlik()
{
    idHilang = cekBerkasHilang(daftarBerkas, folderUtama);   // fungsi Anggota 1
    bangunTampilan();                                        // berkas hilang jadi abu-abu

    if (idHilang.empty()) {
        QMessageBox::information(this, "Periksa Berkas", "Semua berkas lengkap.");
    } else {
        QMessageBox::warning(this, "Periksa Berkas",
                             QString("%1 berkas hilang dari folder BerkasKu.").arg(static_cast<int>(idHilang.size())));
    }
}


// ====================================================================
// btnKelolaMK: buka DialogMatkul (tambah / hapus mata kuliah)
// ====================================================================
void MainWindow::kelolaMKKlik()
{
    DialogMatkul dialog(daftarMatkul, csvMatkul, this);
    dialog.exec();      // data disimpan otomatis saat dialog ditutup
}
