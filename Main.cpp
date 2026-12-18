#include "header.h"
#include <limits>

int main() {
    address_anggota anggotaList;
    address_buku bukuList;
    createListAnggota(anggotaList);
    createListBuku(bukuList);

    anggota dummyAnggota[] = {
        {"Andi", "A001"},
        {"Budi", "A002"},
        {"Citra", "A003"},
        {"Dewi", "A004"},
        {"Eko", "A005"}
    };
    buku dummyBuku[] = {
        {"Pemrograman C++", "B001", 2},
        {"Struktur Data", "B002", 3},
        {"Algoritma", "B003", 1},
        {"Basis Data", "B004", 2},
        {"Jaringan Komputer", "B005", 4}
    };

    for (int i = 0; i < 5; ++i) {
        insertAnggota(anggotaList, dummyAnggota[i]);
        insertBuku(bukuList, dummyBuku[i]);
    }

    enum TahapMenu {
        MENU_UTAMA,
        JALANKAN_FUNGSI,
        MENU_HASIL
    };
    TahapMenu tahap = MENU_UTAMA;
    bool programBerjalan = true;
    int pilihanFungsi = 0;

    while (programBerjalan) {
        switch (tahap) {
            case MENU_UTAMA: {
                cout << "\n=== Aplikasi Perpustakaan ===" << endl;
                cout << "1.  Tampilkan semua anggota" << endl;
                cout << "2.  Tampilkan semua buku" << endl;
                cout << "3.  Tambah anggota" << endl;
                cout << "4.  Tambah buku" << endl;
                cout << "5.  Cari anggota" << endl;
                cout << "6.  Cari buku" << endl;
                cout << "7.  Pinjam buku" << endl;
                cout << "8.  Kembalikan buku" << endl;
                cout << "9.  Tampilkan buku yang dipinjam anggota" << endl;
                cout << "10. Tampilkan anggota peminjam buku" << endl;
                cout << "11. Hapus anggota" << endl;
                cout << "12. Hapus buku" << endl;
                cout << "0.  Matikan program" << endl;
                cout << "Pilihan: ";

                if (!(cin >> pilihanFungsi)) {
                    if (cin.eof()) {
                        programBerjalan = false;
                        break;
                    }
                    cout << "Pilihan harus berupa angka." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }

                if (pilihanFungsi == 0) {
                    programBerjalan = false;
                } else if (pilihanFungsi >= 1 && pilihanFungsi <= 12) {
                    tahap = JALANKAN_FUNGSI;
                } else {
                    cout << "Pilihan tidak tersedia. Silakan pilih lagi." << endl;
                }
                break;
            }
            case JALANKAN_FUNGSI: {
                string id;
                string kode;
                switch (pilihanFungsi) {
                    case 1:
                        viewAnggota(anggotaList);
                        break;
                    case 2:
                        viewBuku(bukuList);
                        break;
                    case 3: {
                        anggota data;
                        cout << "Nama anggota: ";
                        cin >> ws;
                        getline(cin, data.nama);
                        cout << "ID anggota: ";
                        getline(cin, data.idanggota);
                        insertAnggota(anggotaList, data);
                        cout << "Anggota berhasil ditambahkan." << endl;
                        break;
                    }
                    case 4: {
                        buku data;
                        cout << "Judul buku: ";
                        cin >> ws;
                        getline(cin, data.judul);
                        cout << "Kode buku: ";
                        getline(cin, data.kode);
                        cout << "Stok: ";
                        if (!(cin >> data.stok)) {
                            cout << "Stok harus berupa angka. Data tidak ditambahkan." << endl;
                            if (cin.eof()) {
                                programBerjalan = false;
                                break;
                            }
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            break;
                        }
                        insertBuku(bukuList, data);
                        cout << "Buku berhasil ditambahkan." << endl;
                        break;
                    }
                    case 5: {
                        cout << "ID anggota: ";
                        cin >> id;
                        viewAnggotaById(anggotaList, id);
                        break;
                    }
                    case 6: {
                        cout << "Kode buku: ";
                        cin >> kode;
                        viewBukuByKode(bukuList, kode);
                        break;
                    }
                    case 7:
                        cout << "ID anggota: ";
                        cin >> id;
                        cout << "Kode buku: ";
                        cin >> kode;
                        pinjamBuku(anggotaList, bukuList, id, kode);
                        cout << "Permintaan peminjaman diproses." << endl;
                        break;
                    case 8:
                        cout << "ID anggota: ";
                        cin >> id;
                        cout << "Kode buku: ";
                        cin >> kode;
                        kembalikanBuku(anggotaList, bukuList, id, kode);
                        cout << "Permintaan pengembalian diproses." << endl;
                        break;
                    case 9:
                        cout << "ID anggota: ";
                        cin >> id;
                        showBukuByAnggota(anggotaList, id);
                        break;
                    case 10:
                        cout << "Kode buku: ";
                        cin >> kode;
                        showAnggotaByBuku(anggotaList, kode); // Sebelumnya: bukuList
                        break;
                    case 11:
                        cout << "ID anggota yang dihapus: ";
                        cin >> id;
                        deleteAnggota(anggotaList, id);
                        cout << "Permintaan penghapusan anggota diproses." << endl;
                        break;
                    case 12:
                        cout << "Kode buku yang dihapus: ";
                        cin >> kode;
                        deleteBuku(anggotaList, bukuList, kode); // Sebelumnya: hanya bukuList
                        cout << "Permintaan penghapusan buku diproses." << endl;
                        break;
                }

                if (programBerjalan) {
                    tahap = MENU_HASIL;
                }
                break;
            }
            case MENU_HASIL: {
                cout << "\n=== Menu Hasil ===" << endl;
                cout << "1. Kembali ke menu utama" << endl;
                cout << "2. Ulangi fungsi ini" << endl;
                cout << "0. Matikan program" << endl;
                cout << "Pilihan: ";

                int pilihanHasil;
                if (!(cin >> pilihanHasil)) {
                    if (cin.eof()) {
                        programBerjalan = false;
                        break;
                    }
                    cout << "Pilihan harus berupa angka." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }

                if (pilihanHasil == 1) {
                    tahap = MENU_UTAMA;
                } else if (pilihanHasil == 2) {
                    tahap = JALANKAN_FUNGSI;
                } else if (pilihanHasil == 0) {
                    programBerjalan = false;
                } else {
                    cout << "Pilihan tidak tersedia. Silakan pilih lagi." << endl;
                }
                break;
            }
        }
    }

    cout << "Program dimatikan." << endl;
    return 0;
}