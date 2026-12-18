#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

struct anggota {
    string nama;
    string idanggota;
};

struct buku {
    string judul;
    string kode;
    int stok;
};

struct elementanggota;
struct elementbuku;
struct relasi;

typedef elementanggota *address_anggota;
typedef elementbuku *address_buku;
typedef relasi *address_relasi;

struct relasi {
    address_relasi next;
    address_buku next_buku;
};

struct elementanggota {
    anggota data;
    address_anggota next;
    address_anggota prev;
    address_relasi firstrelasi;
};

struct elementbuku {
    buku data;
    address_buku next;
    address_buku prev;
};

void createListAnggota(address_anggota &list);
void createListBuku(address_buku &list);
address_anggota createElementAnggota(const anggota &data);
address_buku createElementBuku(const buku &data);
void insertAnggota(address_anggota &list, anggota data);
void insertBuku(address_buku &list, buku data);
address_anggota searchAnggota(address_anggota list, string id);
address_buku searchBuku(address_buku list, string kode);
void viewAnggota(address_anggota list);
void viewBuku(address_buku list);
void viewAnggotaById(address_anggota list, string id);
void viewBukuByKode(address_buku list, string kode);
void pinjamBuku(address_anggota listA, address_buku listB, string id, string kode);
void kembalikanBuku(address_anggota listA, address_buku listB, string id, string kode);
void showBukuByAnggota(address_anggota listA, string id);
void showAnggotaByBuku(address_anggota listA, string kode);
void deleteAnggota(address_anggota &listA, string id);
void deleteBuku(address_anggota listA, address_buku &listB, string kode);

#endif