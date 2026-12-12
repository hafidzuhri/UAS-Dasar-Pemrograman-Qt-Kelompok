/*
 * ====================================================================
 *  FILE  : main.cpp
 *  TUGAS : SEMUA ANGGOTA (kecil, cukup dibuat satu orang lalu dipakai bersama)
 * ====================================================================
 *  Titik mulai program. Komputer selalu menjalankan main() lebih dulu.
 */

#include <QApplication>     // pengelola seluruh aplikasi Qt
#include "mainWindow.h"

int main(int argc, char* argv[])
{
    QApplication aplikasi(argc, argv);   // menyiapkan aplikasi Qt

    MainWindow jendela;                  // membuat jendela utama
    jendela.show();                      // menampilkannya

    return aplikasi.exec();              // menjalankan aplikasi sampai jendela ditutup
}
