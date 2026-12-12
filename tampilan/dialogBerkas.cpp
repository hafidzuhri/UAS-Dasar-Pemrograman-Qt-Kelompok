
/*
 * ====================================================================
 *  FILE  : tampilan/dialogBerkas.cpp
 *  TUGAS : ANGGOTA 2  (form tambah berkas)
 * ====================================================================
 *  Form ini hanya MENGUMPULKAN isian pengguna. Pemeriksaannya dikerjakan
 *  validasiBerkas() (Anggota 3), dan penyalinan filenya dikerjakan
 *  tambahBerkas() (Anggota 1) yang dipanggil dari mainWindow.cpp.
 *
 *  Isian yang tidak relevan dinonaktifkan (abu-abu) sesuai kategori:
 *    Kuliah     -> semester, mata kuliah, jenis, minggu, (Soal/Jawaban bila Tugas)
 *    Berkas     -> sub-kategori
 *    Sertifikat -> nama kegiatan
 */

#include "dialogBerkas.h"

#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QLabel>
#include <QPushButton>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFileDialog>          // dialog pilih file
#include <QFileInfo>

#include "logika.h"             // validasiBerkas, buatLokasiBerkas


// ====================================================================
// Konstruktor: membuat semua isian form dan menghubungkannya
// ====================================================================
DialogBerkas::DialogBerkas(const vector<MataKuliah>& matkul, const string& folderUtama,
                           QWidget* parent)
    : QDialog(parent), daftarMatkul(matkul), folderUtama(folderUtama)
{
    setWindowTitle("Tambah Berkas");
    setMinimumWidth(520);

    // ---------- Membuat widget ----------
    txtFile = new QLineEdit;
    txtFile->setReadOnly(true);                // diisi lewat tombol Pilih..., bukan diketik
    txtFile->setPlaceholderText("Belum ada file dipilih");
    btnPilihFile = new QPushButton("Pilih...");

    cmbKategori = new QComboBox;
    cmbKategori->addItems({"Kuliah", "Berkas", "Sertifikat"});

    cmbSemester = new QComboBox;
    for (int s = 1; s <= 8; s++) cmbSemester->addItem(QString::number(s));

    cmbMK = new QComboBox;                     // diisi oleh semesterBerubah()

    cmbJenis = new QComboBox;
    cmbJenis->addItems({"Materi", "Tugas"});

    spnMinggu = new QSpinBox;
    spnMinggu->setRange(1, 16);

    cmbSubJenis = new QComboBox;
    cmbSubJenis->addItems({"Soal", "Jawaban"});

    lblSubFolder = new QLabel("Sub-kategori / kegiatan:");
    txtSubFolder = new QLineEdit;

    txtNamaFile = new QLineEdit;               // nama file (boleh diganti)
    lblEkstensi = new QLabel;                  // ekstensi, misalnya ".pdf" (terkunci)

    lblLokasi = new QLabel;
    lblLokasi->setWordWrap(true);
    lblLokasi->setStyleSheet("color: gray;");

    lblError = new QLabel;
    lblError->setWordWrap(true);
    lblError->setStyleSheet("color: red;");

    btnSimpan = new QPushButton("Simpan");
    btnBatal  = new QPushButton("Batal");
    // Supaya menekan Enter di kotak isian tidak menekan tombol yang salah
    btnPilihFile->setAutoDefault(false);
    btnBatal->setAutoDefault(false);
    btnSimpan->setDefault(true);

    // ---------- Menyusun tata letak ----------
    QHBoxLayout* barisFile = new QHBoxLayout;
    barisFile->addWidget(txtFile);
    barisFile->addWidget(btnPilihFile);

    QHBoxLayout* barisNama = new QHBoxLayout;
    barisNama->addWidget(txtNamaFile);
    barisNama->addWidget(lblEkstensi);

    QFormLayout* form = new QFormLayout;       // susunan "label : isian"
    form->addRow("File:", barisFile);
    form->addRow("Kategori:", cmbKategori);
    form->addRow("Semester:", cmbSemester);
    form->addRow("Mata kuliah:", cmbMK);
    form->addRow("Jenis:", cmbJenis);
    form->addRow("Minggu ke-:", spnMinggu);
    form->addRow("Soal / Jawaban:", cmbSubJenis);
    form->addRow(lblSubFolder, txtSubFolder);
    form->addRow("Nama file:", barisNama);
    form->addRow("Lokasi:", lblLokasi);

    QHBoxLayout* barisTombol = new QHBoxLayout;
    barisTombol->addStretch();
    barisTombol->addWidget(btnSimpan);
    barisTombol->addWidget(btnBatal);

    QVBoxLayout* susunan = new QVBoxLayout(this);
    susunan->addLayout(form);
    susunan->addWidget(lblError);
    susunan->addLayout(barisTombol);

    // ---------- Menghubungkan kejadian dengan fungsinya ----------
    connect(btnPilihFile, &QPushButton::clicked, this, &DialogBerkas::pilihFile);
    connect(btnSimpan,    &QPushButton::clicked, this, &DialogBerkas::simpan);
    connect(btnBatal,     &QPushButton::clicked, this, &QDialog::reject);   // Batal = tutup, data tetap

    connect(cmbKategori, &QComboBox::currentTextChanged, this, &DialogBerkas::kategoriBerubah);
    connect(cmbSemester, &QComboBox::currentTextChanged, this, &DialogBerkas::semesterBerubah);
    connect(cmbJenis,    &QComboBox::currentTextChanged, this, &DialogBerkas::jenisBerubah);

    // Setiap isian berubah -> lokasi pratinjau (lblLokasi) diperbarui
    connect(cmbMK,        &QComboBox::currentTextChanged, this, &DialogBerkas::perbaruiLokasi);
    connect(cmbSubJenis,  &QComboBox::currentTextChanged, this, &DialogBerkas::perbaruiLokasi);
    connect(spnMinggu, QOverload<int>::of(&QSpinBox::valueChanged), this, &DialogBerkas::perbaruiLokasi);
    connect(txtSubFolder, &QLineEdit::textChanged, this, &DialogBerkas::perbaruiLokasi);
    connect(txtNamaFile,  &QLineEdit::textChanged, this, &DialogBerkas::perbaruiLokasi);

    // Keadaan awal form
    semesterBerubah();      // isi pilihan mata kuliah untuk semester 1
    kategoriBerubah();      // nonaktifkan isian yang tidak dipakai
}


// ====================================================================
// btnPilihFile: buka dialog pilih file, isi txtFile, txtNamaFile, lblEkstensi
// ====================================================================
void DialogBerkas::pilihFile()
{
    QString path = QFileDialog::getOpenFileName(this, "Pilih file");
    if (path.isEmpty()) return;                // pengguna membatalkan

    QFileInfo info(path);
    txtFile->setText(path);
    txtNamaFile->setText(info.completeBaseName());     // nama tanpa ekstensi (boleh diganti)
    lblEkstensi->setText(info.suffix().isEmpty() ? QString() : "." + info.suffix());
    perbaruiLokasi();
}


// ====================================================================
// cmbKategori berubah: isian yang tidak dipakai dinonaktifkan
// ====================================================================
void DialogBerkas::kategoriBerubah()
{
    QString kategori = cmbKategori->currentText();
    bool kuliah = (kategori == "Kuliah");

    cmbSemester->setEnabled(kuliah);
    cmbMK->setEnabled(kuliah);
    cmbJenis->setEnabled(kuliah);
    spnMinggu->setEnabled(kuliah);
    txtSubFolder->setEnabled(!kuliah);
    jenisBerubah();                            // cmbSubJenis ikut diatur

    // Tulisan di samping txtSubFolder menyesuaikan kategori
    if (kategori == "Berkas")           lblSubFolder->setText("Sub-kategori:");
    else if (kategori == "Sertifikat")  lblSubFolder->setText("Nama kegiatan:");
    else                                lblSubFolder->setText("Sub-kategori / kegiatan:");

    perbaruiLokasi();
}


// ====================================================================
// cmbSemester berubah: cmbMK diisi mata kuliah milik semester tersebut
// ====================================================================
void DialogBerkas::semesterBerubah()
{
    cmbMK->clear();
    int semester = cmbSemester->currentText().toInt();
    for (const MataKuliah& mk : daftarMatkul) {
        if (mk.semester == semester) {
            cmbMK->addItem(QString::fromStdString(mk.nama));
        }
    }
    perbaruiLokasi();
}


// ====================================================================
// cmbJenis berubah: Soal/Jawaban hanya aktif jika jenisnya Tugas
// ====================================================================
void DialogBerkas::jenisBerubah()
{
    bool kuliah = (cmbKategori->currentText() == "Kuliah");
    bool tugas  = (cmbJenis->currentText() == "Tugas");
    cmbSubJenis->setEnabled(kuliah && tugas);
    perbaruiLokasi();
}


// ====================================================================
// ambilBerkas: mengubah isian form menjadi struct Berkas
//   Isian yang tidak dipakai diisi "-" (teks) atau 0 (angka),
//   sesuai aturan di data.h. Id diisi 0 dulu; id asli dibuat
//   tambahBerkas().
// ====================================================================
Berkas DialogBerkas::ambilBerkas() const
{
    Berkas b;
    b.id       = 0;
    b.kategori = cmbKategori->currentText().toStdString();

    // Nama file = nama yang diketik + ekstensi terkunci. Jika nama kosong -> "" (ditolak validasi)
    QString nama = txtNamaFile->text().trimmed();
    b.namaFile = nama.isEmpty() ? string() : (nama + lblEkstensi->text()).toStdString();

    if (b.kategori == "Kuliah") {
        b.semester  = cmbSemester->currentText().toInt();
        b.namaMK    = cmbMK->currentText().toStdString();       // kosong jika belum ada mata kuliah
        b.jenis     = cmbJenis->currentText().toStdString();
        b.minggu    = spnMinggu->value();
        b.subJenis  = (b.jenis == "Tugas") ? cmbSubJenis->currentText().toStdString() : "-";
        b.subFolder = "-";
    } else {
        b.semester  = 0;
        b.namaMK    = "-";
        b.jenis     = "-";
        b.minggu    = 0;
        b.subJenis  = "-";
        b.subFolder = txtSubFolder->text().trimmed().toStdString();
    }
    return b;
}

string DialogBerkas::pathAsli() const
{
    return txtFile->text().toStdString();
}


// ====================================================================
// perbaruiLokasi: menampilkan pratinjau lokasi file memakai buatLokasiBerkas()
// ====================================================================
void DialogBerkas::perbaruiLokasi()
{
    // lblLokasi bisa terpanggil saat form masih disusun; pastikan sudah ada
    if (!lblLokasi || !lblError) return;

    lblLokasi->setText("BerkasKu/" + QString::fromStdString(buatLokasiBerkas(ambilBerkas())));
    lblError->clear();                         // pesan kesalahan lama dihapus saat isian berubah
}


// ====================================================================
// btnSimpan: validasiBerkas(); jika valid tutup form (Accepted),
// jika tidak tampilkan pesan di lblError dan form tetap terbuka.
// ====================================================================
void DialogBerkas::simpan()
{
    Berkas b = ambilBerkas();
    string pesan;

    if (!validasiBerkas(b, pathAsli(), folderUtama, pesan)) {   // fungsi Anggota 3
        lblError->setText(QString::fromStdString(pesan));
        return;                                // form tetap terbuka
    }
    accept();                                  // tutup form dengan hasil Accepted
}
