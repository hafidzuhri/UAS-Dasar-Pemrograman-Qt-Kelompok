# ====================================================================
#  FILE  : BerkasKu.pro  (file proyek Qt)
#  TUGAS : SEMUA ANGGOTA
# ====================================================================
#  Fungsinya seperti "daftar isi proyek": memberi tahu Qt file apa saja
#  yang harus di-compile dan modul Qt apa yang dipakai.
#  Kalau menambah file baru, tulis namanya di SOURCES / HEADERS di bawah.

QT       += core gui widgets          # modul Qt yang dipakai (widgets = tombol, jendela, dll)
CONFIG   += c++17                     # versi bahasa C++

TARGET    = BerkasKu                  # nama program hasil compile
TEMPLATE  = app

# Folder yang dicari saat menulis #include "data.h", #include "logika.h", dst.
INCLUDEPATH += struktur file logika tampilan

SOURCES += \
    main.cpp \
    file/fileBerkas.cpp \
    logika/lokasi.cpp \
    logika/validasi.cpp \
    logika/matkul.cpp \
    tampilan/mainWindow.cpp \
    tampilan/dialogBerkas.cpp \
    tampilan/dialogMatkul.cpp

HEADERS += \
    struktur/data.h \
    file/fileBerkas.h \
    logika/logika.h \
    tampilan/mainWindow.h \
    tampilan/dialogBerkas.h \
    tampilan/dialogMatkul.h
