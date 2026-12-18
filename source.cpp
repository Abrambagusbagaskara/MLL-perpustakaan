#include "header.h"

void createListAnggota(address_anggota &list) {
    list = nullptr;
}

void createListBuku(address_buku &list) {
    list = nullptr;
}

address_anggota createElementAnggota(const anggota &data) {
    address_anggota element = new elementanggota;
    element->data = data;
    element->next = nullptr;
    element->prev = nullptr;
    element->firstrelasi = nullptr;
    return element;
}

address_buku createElementBuku(const buku &data) {
    address_buku element = new elementbuku;
    element->data = data;
    element->next = nullptr;
    element->prev = nullptr;
    return element;
}

void insertAnggota(address_anggota &list, anggota data) {
    address_anggota element = createElementAnggota(data);
    if (list == nullptr) {
        list = element;
        return;
    }

    address_anggota last = list;
    while (last->next != nullptr) {
        last = last->next;
    }
    last->next = element;
    element->prev = last;
}

void insertBuku(address_buku &list, buku data) {
    address_buku element = createElementBuku(data);
    if (list == nullptr) {
        list = element;
        return;
    }

    address_buku last = list;
    while (last->next != nullptr) {
        last = last->next;
    }
    last->next = element;
    element->prev = last;
}

address_anggota searchAnggota(address_anggota list, string id) {
    address_anggota current = list;
    while (current != nullptr) {
        if (current->data.idanggota == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

address_buku searchBuku(address_buku list, string kode) {
    address_buku current = list;
    while (current != nullptr) {
        if (current->data.kode == kode) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

// --- TAMPILAN TABEL ---

void viewAnggota(address_anggota list) {
    if (list == nullptr) {
        cout << "Daftar anggota kosong." << endl;
        return;
    }

    cout << "\n+----+------------+----------------------+" << endl;
    cout << "| " << left << setw(2) << "No"
         << " | " << setw(10) << "ID Anggota"
         << " | " << setw(20) << "Nama" << " |" << endl;
    cout << "+----+------------+----------------------+" << endl;

    address_anggota current = list;
    int no = 1;
    while (current != nullptr) {
        cout << "| " << left << setw(2) << no++
             << " | " << setw(10) << current->data.idanggota
             << " | " << setw(20) << current->data.nama << " |" << endl;
        current = current->next;
    }
    cout << "+----+------------+----------------------+" << endl;
}

void viewBuku(address_buku list) {
    if (list == nullptr) {
        cout << "Daftar buku kosong." << endl;
        return;
    }

    cout << "\n+----+-----------+-------------------------+------+" << endl;
    cout << "| " << left << setw(2) << "No"
         << " | " << setw(9) << "Kode Buku"
         << " | " << setw(23) << "Judul"
         << " | " << setw(4) << "Stok" << " |" << endl;
    cout << "+----+-----------+-------------------------+------+" << endl;

    address_buku current = list;
    int no = 1;
    while (current != nullptr) {
        cout << "| " << left << setw(2) << no++
             << " | " << setw(9) << current->data.kode
             << " | " << setw(23) << current->data.judul
             << " | " << setw(4) << current->data.stok << " |" << endl;
        current = current->next;
    }
    cout << "+----+-----------+-------------------------+------+" << endl;
}

void viewAnggotaById(address_anggota list, string id) {
    address_anggota result = searchAnggota(list, id);
    if (result == nullptr) {
        cout << "Anggota tidak ditemukan." << endl;
        return;
    }

    cout << "\n+------------+----------------------+" << endl;
    cout << "| " << left << setw(10) << "ID Anggota"
         << " | " << setw(20) << "Nama" << " |" << endl;
    cout << "+------------+----------------------+" << endl;
    cout << "| " << left << setw(10) << result->data.idanggota
         << " | " << setw(20) << result->data.nama << " |" << endl;
    cout << "+------------+----------------------+" << endl;
}

void viewBukuByKode(address_buku list, string kode) {
    address_buku result = searchBuku(list, kode);
    if (result == nullptr) {
        cout << "Buku tidak ditemukan." << endl;
        return;
    }

    cout << "\n+-----------+-------------------------+------+" << endl;
    cout << "| " << left << setw(9) << "Kode Buku"
         << " | " << setw(23) << "Judul"
         << " | " << setw(4) << "Stok" << " |" << endl;
    cout << "+-----------+-------------------------+------+" << endl;
    cout << "| " << left << setw(9) << result->data.kode
         << " | " << setw(23) << result->data.judul
         << " | " << setw(4) << result->data.stok << " |" << endl;
    cout << "+-----------+-------------------------+------+" << endl;
}

// --- TRANSAKSI PEMINJAMAN (RELASI 1 ARAH) ---

void pinjamBuku(address_anggota listA, address_buku listB, string id, string kode) {
    address_anggota anggotaNode = searchAnggota(listA, id);
    address_buku bukuNode = searchBuku(listB, kode);

    if (anggotaNode == nullptr || bukuNode == nullptr) {
        cout << "Gagal: Anggota atau buku tidak ditemukan." << endl;
        return;
    }
    if (bukuNode->data.stok <= 0) {
        cout << "Gagal: Stok buku habis." << endl;
        return;
    }

    // Cek agar tidak meminjam buku yang sama 2 kali
    address_relasi current = anggotaNode->firstrelasi;
    while (current != nullptr) {
        if (current->next_buku == bukuNode) {
            cout << "Gagal: Anggota sudah meminjam buku ini." << endl;
            return;
        }
        current = current->next;
    }

    address_relasi relasiBaru = new relasi;
    relasiBaru->next_buku = bukuNode;
    relasiBaru->next = anggotaNode->firstrelasi;
    anggotaNode->firstrelasi = relasiBaru;
    bukuNode->data.stok--;
    cout << "Berhasil meminjam buku." << endl;
}

void kembalikanBuku(address_anggota listA, address_buku listB, string id, string kode) {
    address_anggota anggotaNode = searchAnggota(listA, id);
    address_buku bukuNode = searchBuku(listB, kode);
    if (anggotaNode == nullptr || bukuNode == nullptr) {
        cout << "Gagal: Anggota atau buku tidak ditemukan." << endl;
        return;
    }

    address_relasi current = anggotaNode->firstrelasi;
    address_relasi previous = nullptr;
    while (current != nullptr && current->next_buku != bukuNode) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Gagal: Anggota tidak sedang meminjam buku ini." << endl;
        return;
    }

    if (previous == nullptr) {
        anggotaNode->firstrelasi = current->next;
    } else {
        previous->next = current->next;
    }

    delete current;
    bukuNode->data.stok++;
    cout << "Berhasil mengembalikan buku." << endl;
}

// --- LIHAT RELASI (DALAM TABEL) ---

void showBukuByAnggota(address_anggota listA, string id) {
    address_anggota anggotaNode = searchAnggota(listA, id);
    if (anggotaNode == nullptr) {
        cout << "Anggota tidak ditemukan." << endl;
        return;
    }

    address_relasi current = anggotaNode->firstrelasi;
    if (current == nullptr) {
        cout << "Anggota ini tidak sedang meminjam buku." << endl;
        return;
    }

    cout << "\nBuku yang dipinjam oleh " << anggotaNode->data.nama << ":" << endl;
    cout << "+----+-----------+-------------------------+" << endl;
    cout << "| " << left << setw(2) << "No"
         << " | " << setw(9) << "Kode Buku"
         << " | " << setw(23) << "Judul" << " |" << endl;
    cout << "+----+-----------+-------------------------+" << endl;

    int no = 1;
    while (current != nullptr) {
        if (current->next_buku != nullptr) {
            cout << "| " << left << setw(2) << no++
                 << " | " << setw(9) << current->next_buku->data.kode
                 << " | " << setw(23) << current->next_buku->data.judul << " |" << endl;
        }
        current = current->next;
    }
    cout << "+----+-----------+-------------------------+" << endl;
}

void showAnggotaByBuku(address_anggota listA, string kode) {
    bool adaPeminjam = false;
    int no = 1;

    address_anggota currentA = listA;
    while (currentA != nullptr) {
        address_relasi currentR = currentA->firstrelasi;
        while (currentR != nullptr) {
            if (currentR->next_buku != nullptr && currentR->next_buku->data.kode == kode) {
                if (!adaPeminjam) {
                    cout << "\nAnggota yang meminjam buku " << kode << ":" << endl;
                    cout << "+----+------------+----------------------+" << endl;
                    cout << "| " << left << setw(2) << "No"
                         << " | " << setw(10) << "ID Anggota"
                         << " | " << setw(20) << "Nama" << " |" << endl;
                    cout << "+----+------------+----------------------+" << endl;
                    adaPeminjam = true;
                }
                cout << "| " << left << setw(2) << no++
                     << " | " << setw(10) << currentA->data.idanggota
                     << " | " << setw(20) << currentA->data.nama << " |" << endl;
                break;
            }
            currentR = currentR->next;
        }
        currentA = currentA->next;
    }

    if (adaPeminjam) {
        cout << "+----+------------+----------------------+" << endl;
    } else {
        cout << "Tidak ada anggota yang meminjam buku dengan kode " << kode << "." << endl;
    }
}

// --- HAPUS DATA ---

void deleteAnggota(address_anggota &listA, string id) {
    address_anggota current = searchAnggota(listA, id);
    if (current == nullptr) {
        cout << "Anggota tidak ditemukan." << endl;
        return;
    }

    // Hapus semua relasi milik anggota ini dan kembalikan stok buku
    address_relasi relasiCurrent = current->firstrelasi;
    while (relasiCurrent != nullptr) {
        address_relasi relasiNext = relasiCurrent->next;
        if (relasiCurrent->next_buku != nullptr) {
            relasiCurrent->next_buku->data.stok++;
        }
        delete relasiCurrent;
        relasiCurrent = relasiNext;
    }

    if (current->prev != nullptr) {
        current->prev->next = current->next;
    } else {
        listA = current->next;
    }
    if (current->next != nullptr) {
        current->next->prev = current->prev;
    }
    delete current;
    cout << "Anggota berhasil dihapus." << endl;
}

void deleteBuku(address_anggota listA, address_buku &listB, string kode) {
    address_buku current = searchBuku(listB, kode);
    if (current == nullptr) {
        cout << "Buku tidak ditemukan." << endl;
        return;
    }

    // Putus semua relasi di seluruh anggota yang menunjuk ke buku ini
    address_anggota currentA = listA;
    while (currentA != nullptr) {
        address_relasi relasiCurrent = currentA->firstrelasi;
        address_relasi relasiPrev = nullptr;
        while (relasiCurrent != nullptr) {
            if (relasiCurrent->next_buku == current) {
                address_relasi toDelete = relasiCurrent;
                if (relasiPrev == nullptr) {
                    currentA->firstrelasi = relasiCurrent->next;
                } else {
                    relasiPrev->next = relasiCurrent->next;
                }
                relasiCurrent = relasiCurrent->next;
                delete toDelete;
            } else {
                relasiPrev = relasiCurrent;
                relasiCurrent = relasiCurrent->next;
            }
        }
        currentA = currentA->next;
    }

    if (current->prev != nullptr) {
        current->prev->next = current->next;
    } else {
        listB = current->next;
    }
    if (current->next != nullptr) {
        current->next->prev = current->prev;
    }
    delete current;
    cout << "Buku berhasil dihapus." << endl;
}