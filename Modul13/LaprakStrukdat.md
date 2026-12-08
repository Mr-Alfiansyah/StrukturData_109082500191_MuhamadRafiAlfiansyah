# <h1 align="center">Laporan Praktikum 13 - MULTI LINKED LIST </h1>

<p align="center">Muhamad Rafi Alfiansyah - 109082500191</p>

## Dasar Teori

### A. Linked List

Linked List merupakan struktur data yang terdiri dari elemen-elemen yang saling terhubung melalui pointer. Setiap elemen menyimpan informasi dan alamat elemen lain. Pada representasi Doubly Linked List, setiap elemen memiliki dua pointer, yaitu `next` dan `prev`. Pointer `next` digunakan untuk menunjuk elemen berikutnya, sedangkan `prev` menunjuk elemen sebelumnya. Dengan demikian, elemen dalam list dapat dihubungkan melalui dua arah.

### B. Multi Linked List

Multi Linked List merupakan kumpulan beberapa list yang berbeda tetapi memiliki keterhubungan satu sama lain. Setiap elemen dalam Multi Linked List dapat memiliki list sendiri. Struktur ini umumnya terdiri dari list induk (parent) dan list anak (child). Pada Modul 13, contohnya menggunakan list pegawai sebagai list induk dan list anak sebagai list yang terhubung dengan masing-masing pegawai. Dengan struktur tersebut, satu elemen induk dapat memiliki beberapa elemen anak.

### C. Representasi List Induk dan List Anak

Pada Multi Linked List, terdapat dua jenis list, yaitu list induk dan list anak. List induk memiliki elemen yang menyimpan informasi serta pointer `next` dan `prev`. Setiap elemen induk juga memiliki `lanak` yang digunakan untuk menyimpan list anak miliknya. Sementara itu, list anak memiliki informasi dan pointer `next` serta `prev`. Masing-masing list memiliki pointer `first` dan `last` untuk menunjukkan elemen pertama dan terakhir. Struktur ini memungkinkan setiap induk memiliki kumpulan anak yang terhubung secara terpisah.

### D. Operasi pada Multi Linked List

Operasi pada Multi Linked List meliputi penyisipan dan penghapusan elemen induk maupun anak. Untuk menyisipkan elemen anak, posisi induknya harus diketahui terlebih dahulu. Setelah induk ditemukan, elemen anak dapat ditambahkan ke dalam list anak milik induk tersebut. Sementara itu, penyisipan elemen induk menggunakan konsep yang sama seperti pada Singly, Doubly, dan Circular Linked List.

Penghapusan elemen anak dilakukan dengan mengetahui induk yang memiliki anak tersebut. Jika elemen induk dihapus, seluruh elemen anak yang terhubung dengannya juga harus dihapus terlebih dahulu. Setelah itu, elemen induk dapat dihapus dari list. Dengan memperhatikan hubungan antara induk dan anak, proses penyisipan maupun penghapusan dapat dilakukan tanpa merusak hubungan antar-elemen dalam list.

### E. Circular Singly Linked List

Circular Singly Linked List merupakan struktur data linked list satu arah yang elemen terakhirnya menunjuk kembali ke elemen pertama. Berbeda dengan linked list biasa yang bagian akhirnya menunjuk ke `Nil`, pada circular linked list hubungan antar-elemen membentuk lingkaran. Struktur ini menggunakan pointer `next` untuk menghubungkan setiap elemen dan pointer `First` untuk menunjukkan elemen pertama. Dalam implementasinya, operasi seperti `insertFirst`, `insertAfter`, `insertLast`, `deleteFirst`, `deleteAfter`, `deleteLast`, dan `findElm` harus memperhatikan hubungan melingkar agar list tetap terhubung. Pada latihan Modul 13, circular linked list digunakan untuk menyimpan data mahasiswa yang terdiri dari nama, NIM, jenis kelamin, dan IPK. Pencarian elemen dilakukan berdasarkan NIM, sedangkan `printInfo` digunakan untuk menampilkan seluruh data mahasiswa dalam list.


## Guided 

### Implementasi Multi Linked List Menu Restoran

**`mll.h`**

```cpp
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct kategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    kategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

bool IsEmptyInduk(listInduk Linduk);
bool IsEmptyAnak(listAnak Lanak);
void createListInduk(listInduk &Linduk);
void createListAnak(listAnak &Lanak);

NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

void insertFirstInduk(listInduk &Linduk, NodeParent nodebaruParent);
void insertLastInduk(listInduk &Linduk, NodeParent nodebaruParent);
void insertAfterParent(listInduk &Linduk, NodeParent nodebaruParent, NodeParent nodeInduk);
void deleteFirstParent(listInduk &Linduk);
void deleteLastParent(listInduk &Linduk);
void deleteAfterParent(listInduk &Linduk, NodeParent nodePrev);
void findParentByID(listInduk Linduk, string IDcari, string newNamaKategori);

void insertFirstChild(listAnak &Lanak, NodeChild nodebaruChild);
void insertLastChild(listAnak &Lanak, NodeChild nodebaruChild);
void insertAfterChild(listAnak &Lanak, NodeChild nodebaruChild, NodeChild nodeprevChild);
void deleteFirstChild(listAnak &Lanak);
void deleteLastChild(listAnak &Lanak);
void deleteAfterChild(listAnak &Lanak, NodeChild nodeprev);
void findChildByID(listInduk &Linduk, string IDcari);
void updateDataChildByID(listInduk &Linduk, string IDcari, string newNamaMakanan, float newHarga);

void printStrukturMLL(listInduk &Linduk);
void printListInduk(listInduk &Linduk);
void printListAnak(listInduk &Linduk, NodeParent nodeInduk);

void hapusListInduk(listInduk &Linduk);
void hapusListAnak(listAnak &Lanak);

#endif
```

**`mll.cpp`**

```cpp
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

**`main.cpp`**

```cpp
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```

Multi Linked List digunakan untuk menyusun menu restoran berdasarkan kategori. Setiap kategori berperan sebagai parent yang memiliki beberapa menu sebagai child, lengkap dengan ID, nama, dan harga. Operasi yang dilakukan meliputi menambah, menghapus, mencari, dan mengubah data. Selain itu, tersedia fungsi untuk menampilkan seluruh kategori beserta menunya. Semua fungsi tersebut dicoba di main menggunakan kategori makanan berat, minuman, dan dessert.

## Unguided

### 1.  Implementasi Multi Linked List

**`multilist.h`**

```cpp
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL

typedef bool boolean;
typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak{
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

struct elemen_list_induk{
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

boolean ListEmpty(listinduk L);
boolean ListEmptyAnak(listanak L);

void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
boolean fFindElm(listinduk L, address P);
boolean fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeanak X, address_anak P);

void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

void delAll(listinduk &L);

#endif

```

**`multilist.cpp`**

```cpp
#include "multilist.h"

boolean ListEmpty(listinduk L){
    return L.first == Nil;
}
boolean ListEmptyAnak(listanak L){
    return L.first == Nil;
}

void CreateList(listinduk &L){
    L.first = Nil;
    L.last = Nil;
}
void CreateListAnak(listanak &L){
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P){
    address Q = new elemen_list_induk;
    if (Q != Nil){
        Q->info = P;
        Q->next = Nil;
        Q->prev = Nil;
        CreateListAnak(Q->lanak);
    }
    return Q;
}
address_anak alokasiAnak(infotypeanak P){
    address_anak Q = new elemen_list_anak;
    if (Q != Nil){
        Q->info = P;
        Q->next = Nil;
        Q->prev = Nil;
    }
    return Q;
}
void dealokasi(address P){
    delete P;
}
void dealokasiAnak(address_anak P){
    delete P;
}

address findElm(listinduk L, infotypeinduk X){
    address P = L.first;
    while (P != Nil){
        if (P->info == X) return P;
        P = P->next;
    }
    return Nil;
}
address_anak findElm(listanak Lanak, infotypeanak X){
    address_anak P = Lanak.first;
    while (P != Nil){
        if (P->info == X) return P;
        P = P->next;
    }
    return Nil;
}
boolean fFindElm(listinduk L, address P){
    address Q = L.first;
    while (Q != Nil){
        if (Q == P) return true;
        Q = Q->next;
    }
    return false;
}
boolean fFindElmanak(listanak Lanak, address_anak P){
    address_anak Q = Lanak.first;
    while (Q != Nil){
        if (Q == P) return true;
        Q = Q->next;
    }
    return false;
}
address findBefore(listinduk L, address P){
    if (P == Nil || !fFindElm(L, P)) return Nil;
    return P->prev;
}
address_anak findBeforeAnak(listanak Lanak, infotypeanak X, address_anak P){

    if (P == Nil) P = findElm(Lanak, X);
    if (P == Nil) return Nil;
    return P->prev;
}

void insertFirst(listinduk &L, address P){
    if (ListEmpty(L)){
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}
void insertAfter(listinduk &L, address P, address Prec){
    if (Prec == Nil) return;
    P->next = Prec->next;
    P->prev = Prec;
    if (Prec->next != Nil) Prec->next->prev = P;
    else L.last = P;
    Prec->next = P;
}
void insertLast(listinduk &L, address P){
    if (ListEmpty(L)){
        insertFirst(L, P);
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P){
    if (ListEmptyAnak(L)){
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec){
    if (Prec == Nil) return;
    P->next = Prec->next;
    P->prev = Prec;
    if (Prec->next != Nil) Prec->next->prev = P;
    else L.last = P;
    Prec->next = P;
}
void insertLastAnak(listanak &L, address_anak P){
    if (ListEmptyAnak(L)){
        insertFirstAnak(L, P);
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P){
    P = L.first;
    if (P == Nil) return;
    if (L.first == L.last){
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}
void delLast(listinduk &L, address &P){
    P = L.last;
    if (P == Nil) return;
    if (L.first == L.last){
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}
void delAfter(listinduk &L, address &P, address Prec){
    P = Nil;
    if (Prec == Nil || Prec->next == Nil) return;
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != Nil) P->next->prev = Prec;
    else L.last = Prec;
    P->next = Nil;
    P->prev = Nil;
}
void delP(listinduk &L, infotypeinduk X){
    address P = findElm(L, X);
    if (P == Nil) return;
    address Q;
    if (P == L.first)      delFirst(L, Q);
    else if (P == L.last)  delLast(L, Q);
    else                   delAfter(L, Q, P->prev);

    address_anak A;
    while (!ListEmptyAnak(P->lanak)){
        delFirstAnak(P->lanak, A);
        dealokasiAnak(A);
    }
    dealokasi(P);
}

void delFirstAnak(listanak &L, address_anak &P){
    P = L.first;
    if (P == Nil) return;
    if (L.first == L.last){
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}
void delLastAnak(listanak &L, address_anak &P){
    P = L.last;
    if (P == Nil) return;
    if (L.first == L.last){
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec){
    P = Nil;
    if (Prec == Nil || Prec->next == Nil) return;
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != Nil) P->next->prev = Prec;
    else L.last = Prec;
    P->next = Nil;
    P->prev = Nil;
}
void delPAnak(listanak &L, infotypeanak X){
    address_anak P = findElm(L, X);
    if (P == Nil) return;
    address_anak Q;
    if (P == L.first)      delFirstAnak(L, Q);
    else if (P == L.last)  delLastAnak(L, Q);
    else                   delAfterAnak(L, Q, P->prev);
    dealokasiAnak(P);
}

void printInfoAnak(listanak Lanak){
    address_anak P = Lanak.first;
    if (P == Nil){
        cout << "(tidak ada anak)";
    }
    while (P != Nil){
        cout << P->info << " ";
        P = P->next;
    }
}
void printInfo(listinduk L){
    address P = L.first;
    if (P == Nil){
        cout << "List induk kosong" << endl;
        return;
    }
    while (P != Nil){
        cout << "Induk " << P->info << " -> anak: ";
        printInfoAnak(P->lanak);
        cout << endl;
        P = P->next;
    }
}
int nbListAnak(listanak Lanak){
    int n = 0;
    address_anak P = Lanak.first;
    while (P != Nil){
        n++;
        P = P->next;
    }
    return n;
}
int nbList(listinduk L){
    int n = 0;
    address P = L.first;
    while (P != Nil){
        n++;
        P = P->next;
    }
    return n;
}

void delAll(listinduk &L){
    address P;
    address_anak A;
    while (!ListEmpty(L)){
        delFirst(L, P);
        while (!ListEmptyAnak(P->lanak)){
            delFirstAnak(P->lanak, A);
            dealokasiAnak(A);
        }
        dealokasi(P);
    }
}

```

**`main.cpp`**

```cpp
#include "multilist.h"

void tambahAnak(listinduk L, infotypeinduk induk, infotypeanak anak){
    address P = findElm(L, induk);
    if (P != Nil){
        insertLastAnak(P->lanak, alokasiAnak(anak));
    } else {
        cout << "Induk " << induk << " tidak ditemukan" << endl;
    }
}

int main(){
    listinduk L;
    CreateList(L);

    cout << "=== Insert induk (peg 1, 2, 3) ===" << endl;
    insertLast(L, alokasi(1));
    insertLast(L, alokasi(2));
    insertLast(L, alokasi(3));
    printInfo(L);
    cout << "Jumlah induk: " << nbList(L) << endl << endl;

    cout << "=== Insert anak ===" << endl;
    tambahAnak(L, 1, 11);
    tambahAnak(L, 1, 12);
    tambahAnak(L, 1, 13);
    tambahAnak(L, 3, 31);
    tambahAnak(L, 3, 32);
    tambahAnak(L, 9, 99);
    printInfo(L);
    cout << "Jumlah anak peg 1: " << nbListAnak(findElm(L, 1)->lanak) << endl << endl;

    cout << "=== Insert first & after anak pada peg 1 ===" << endl;
    address P1 = findElm(L, 1);
    insertFirstAnak(P1->lanak, alokasiAnak(10));
    insertAfterAnak(P1->lanak, alokasiAnak(115), findElm(P1->lanak, 11));
    printInfo(L);
    cout << endl;

    cout << "=== Delete last anak pada peg 1 ===" << endl;
    address_anak A;
    delLastAnak(P1->lanak, A);
    cout << "Anak terhapus: " << A->info << endl;
    dealokasiAnak(A);
    printInfo(L);
    cout << endl;

    cout << "=== Delete anak 115 (delPAnak) pada peg 1 ===" << endl;
    delPAnak(P1->lanak, 115);
    printInfo(L);
    cout << endl;

    cout << "=== Delete induk peg 1 (anak ikut terhapus) ===" << endl;
    delP(L, 1);
    printInfo(L);
    cout << endl;

    cout << "=== Delete first induk ===" << endl;
    address P;
    delFirst(L, P);
    cout << "Induk terhapus: " << P->info << endl;
    {
        address_anak B;
        while (!ListEmptyAnak(P->lanak)){ delFirstAnak(P->lanak, B); dealokasiAnak(B); }
    }
    dealokasi(P);
    printInfo(L);
    cout << endl;

    cout << "=== delAll ===" << endl;
    delAll(L);
    printInfo(L);
    return 0;
}

```

### 2. Implementasi ADT Circular Linked List

**`circularlist.h`**

```cpp
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
};

struct List {
    address First;
};

void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);

void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);

void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);

address findElm(List L, infotype x);
void printInfo(List L);

#endif

```

**`circularlist.cpp`**

```cpp
#include "circularlist.h"

void createList(List &L){
    L.First = Nil;
}

address alokasi(infotype x){
    address P = new ElmList;
    if (P != Nil){
        P->info = x;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address &P){
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P){
    if (L.First == Nil){
        P->next = P;
        L.First = P;
    } else {
        address Q = L.First;
        while (Q->next != L.First){
            Q = Q->next;
        }
        P->next = L.First;
        Q->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P){
    if (Prec == Nil) return;
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List &L, address P){
    if (L.First == Nil){
        insertFirst(L, P);
    } else {
        address Q = L.First;
        while (Q->next != L.First){
            Q = Q->next;
        }
        Q->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P){
    P = Nil;
    if (L.First == Nil) return;
    if (L.First->next == L.First){
        P = L.First;
        L.First = Nil;
    } else {
        address Q = L.First;
        while (Q->next != L.First){
            Q = Q->next;
        }
        P = L.First;
        L.First = P->next;
        Q->next = L.First;
    }
    P->next = Nil;
}

void deleteAfter(List &L, address Prec, address &P){
    P = Nil;
    if (L.First == Nil || Prec == Nil) return;
    if (Prec->next == L.First){
        deleteFirst(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P){
    P = Nil;
    if (L.First == Nil) return;
    if (L.First->next == L.First){
        P = L.First;
        L.First = Nil;
    } else {
        address Q = L.First;
        while (Q->next->next != L.First){
            Q = Q->next;
        }
        P = Q->next;
        Q->next = L.First;
    }
    P->next = Nil;
}

address findElm(List L, infotype x){
    if (L.First == Nil) return Nil;
    address P = L.First;
    do {
        if (P->info.nim == x.nim) return P;
        P = P->next;
    } while (P != L.First);
    return Nil;
}

void printInfo(List L){
    if (L.First == Nil){
        cout << "List kosong" << endl;
        return;
    }
    address P = L.First;
    do {
        cout << "Nama : " << P->info.nama << endl;
        cout << "NIM  : " << P->info.nim << endl;
        cout << "L/P  : " << P->info.jenis_kelamin << endl;
        cout << "IPK  : " << P->info.ipk << endl;
        cout << endl;
        P = P->next;
    } while (P != L.First);
}

```

**`main.cpp`**

```cpp
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk)
{
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main()
{
    List L, A, B, L2;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout<<"coba insert first, last, dan after"<<endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L,P1);

    P1 = createData("Fahmi", "06", 'l',3.45);
    insertLast(L,P1);
    P1 = createData("Bobi", "02", 'l',3.71);
    insertFirst(L,P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L,P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L,P1);

    x.nim = "07";
    P1 = findElm(L,x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "02";
    P1 = findElm(L,x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L,x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);
    printInfo(L);
    return 0;
}

```

#### Output Unguided 1

![Screenshot Output Unguided 1](Output/ml.png)

Multi Linked List menghubungkan list induk dengan list anak, di mana setiap induk dapat memiliki beberapa anak. Setiap elemen dihubungkan menggunakan pointer next dan prev. Operasinya meliputi penambahan, pencarian, penghapusan, penghitungan jumlah data, dan menampilkan isi list. Jika induk dihapus, seluruh anak yang terhubung dengannya juga ikut dihapus.

#### Output Unguided 2
![Screenshot Output Unguided 2](Output/cl.png)

Circular Linked List menyimpan data mahasiswa dalam bentuk list melingkar, sehingga node terakhir selalu terhubung kembali ke node pertama. Setiap node menyimpan nama, NIM, jenis kelamin, dan IPK. Operasinya meliputi penambahan, penghapusan, pencarian berdasarkan NIM, serta menampilkan seluruh data mahasiswa. Pada main, beberapa data mahasiswa dimasukkan menggunakan fungsi insertFirst, insertLast, dan insertAfter.


## Kesimpulan

Dari praktikum ini saya memahami cara kerja Multi Linked List yang menghubungkan list induk dengan list anak, serta Circular Linked List yang membentuk hubungan melingkar antar-node. Saya juga mempelajari cara menambahkan, mencari, menghapus, dan menampilkan data pada kedua struktur tersebut. Praktikum ini membantu saya memahami penggunaan pointer dalam mengatur hubungan antar-elemen pada linked list.

## Referensi

[1] GeeksforGeeks. (t.t.). Linked List Data Structure. https://www.geeksforgeeks.org/dsa/linked-list-data-structure/

[2] GeeksforGeeks. (t.t.). Doubly Linked List. https://www.geeksforgeeks.org/dsa/doubly-linked-list/

[3] GeeksforGeeks. (t.t.). Circular Linked List. https://www.geeksforgeeks.org/dsa/circular-linked-list/

[4] GeeksforGeeks. (t.t.). Applications, Advantages and Disadvantages of Linked List. https://www.geeksforgeeks.org/dsa/linked-list/