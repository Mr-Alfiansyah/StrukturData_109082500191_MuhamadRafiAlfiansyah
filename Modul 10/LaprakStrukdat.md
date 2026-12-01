# <h1 align="center">Laporan Praktikum Modul 8 - QUEUE </h1>

<p align="center">Muhamad Rafi Alfiansyah - 109082500191</p>

## Dasar Teori

### A. Rekursif

Rekursif adalah proses pengulangan yang dilakukan dengan cara memanggil dirinya sendiri. Sub program rekursif harus punya dua hal: kondisi khusus yang membuat pemanggilan berhenti, dan pemanggilan diri sendiri selama kondisi khusus itu belum terpenuhi. Contoh paling umum adalah perhitungan pangkat dan faktorial. Kelebihannya, algoritma jadi lebih singkat dan mudah dimengerti. Kekurangannya, rekursif butuh memori dan waktu lebih banyak untuk menyimpan activation record, sehingga sering kurang efisien secara algoritmis. Meski begitu, rekursif sangat cocok untuk struktur data yang bentuknya berulang seperti tree, karena setiap subtree sebenarnya adalah tree yang lebih kecil.

### B. Tree

Tree adalah struktur data non-linear, berbeda dengan list, stack, dan queue yang linear. Tree digambarkan sebagai graph tak berarah yang terhubung dan tidak mengandung sirkuit. Sebuah tree bisa kosong (empty tree), hanya punya satu node tanpa pendahulu yang disebut root (akar), dan semua node lainnya hanya punya satu pendahulu. Beberapa istilah penting pada tree:

1. **Parent dan child.** Node di atas disebut parent, node di bawahnya disebut child.
2. **Sibling.** Node-node yang punya parent yang sama.
3. **Path.** Lintasan dari satu node ke node lain, panjangnya dihitung dari jumlah sisi yang dilewati.
4. **Degree.** Jumlah anak dari sebuah node. Derajat maksimum dari semua node adalah derajat tree itu sendiri.
5. **Leaf.** Node yang berderajat nol atau tidak punya anak.
6. **Internal node.** Node yang punya anak.
7. **Height (tinggi).** Jumlah maksimum node pada satu cabang tree.

### C. Binary Tree dan Binary Search Tree

Binary tree adalah tree yang setiap node-nya punya paling banyak dua child, yaitu left child dan right child, tanpa pengecualian. Ada beberapa jenisnya, seperti complete binary tree, extended binary tree, AVL tree, dan heap tree. Praktikum ini difokuskan pada Binary Search Tree (BST), yaitu binary tree yang terurut dengan aturan: semua left child bernilai lebih kecil dari parent-nya, dan semua right child bernilai lebih besar dari parent-nya. Karena aturan ini, nilai terkecil selalu ada di paling kiri dan nilai terbesar di paling kanan. Pada praktikum ini BST direpresentasikan dengan linked list, di mana setiap node menyimpan info, pointer left, dan pointer right.

### D. Operasi pada Binary Search Tree

1. **Insert.** Node baru dibandingkan dengan node yang sedang ditunjuk, mulai dari root. Kalau lebih kecil, node dimasukkan ke left subtree, dan kalau lebih besar, ke right subtree. Proses ini diulang secara rekursif sampai ditemukan posisi kosong (Nil), di situlah node baru ditempatkan.
2. **Update.** Kalau setelah diubah posisi node tidak lagi memenuhi aturan BST, tree harus diregenerasi supaya aturan BST tetap terpenuhi.
3. **Search.** Pencarian dimulai dari root. Kalau nilai yang dicari lebih kecil dari node saat ini, pointer pindah ke child kiri, dan kalau lebih besar, pindah ke child kanan. Pencarian berhenti saat nilai ditemukan atau pointer bernilai Nil.
4. **Delete.** Ada tiga kasus. Kalau node adalah leaf, node langsung dihapus tanpa perubahan lain. Kalau node punya satu child, child tersebut menggantikan posisi parent-nya. Kalau node punya dua child, node diganti dengan node paling kanan di left subtree (nilai terbesar) atau node paling kiri di right subtree (nilai terkecil).
5. **Most-left dan most-right.** Most-left adalah node paling kiri, yaitu nilai terkecil di BST, ditemukan dengan terus mengikuti left child dari root. Most-right adalah node paling kanan, yaitu nilai terbesar, ditemukan dengan terus mengikuti right child.

### E. Traversal pada Binary Tree

Traversal adalah proses mengunjungi setiap node pada tree tepat satu kali. Misalkan R adalah root, T1 adalah subtree kiri, dan T2 adalah subtree kanan. Ada tiga cara traversal, dan semuanya diterapkan secara rekursif pada setiap subtree:

1. **Pre-order:** kunjungi R, lalu T1, lalu T2.
2. **In-order:** kunjungi T1, lalu R, lalu T2.
3. **Post-order:** kunjungi T1, lalu T2, lalu R.

Pada BST, traversal in-order akan selalu menghasilkan data yang terurut dari kecil ke besar.

### F. Operasi pada Latihan

Latihan memakai ADT Binary Search Tree berbasis linked list dengan tipe infotype berupa integer, address berupa pointer ke Node, dan Node yang berisi info serta pointer left dan right. Soal pertama membuat operasi dasar: alokasi untuk membuat node baru, insertNode untuk menyisipkan node sesuai aturan BST, findNode untuk mencari node, dan printInorder untuk menampilkan isi tree secara terurut. Soal kedua menambahkan tiga fungsi rekursif: hitungJumlahNode untuk menghitung banyak node, hitungTotalInfo untuk menjumlahkan seluruh info, dan hitungKedalaman untuk mencari kedalaman maksimal tree. Soal ketiga menampilkan tree secara pre-order dan post-order lewat printPreorder dan printPostorder.

## Guided 1

### 1. Guided Queue Representasi Linked List

**`queue.h`**

```cpp
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <string>
using namespace std;
const int MaxQueue = 20;

struct Node {
    string nama;
    Node* next;
};

struct queue {
    Node *head, *tail;
};

void createQueue(queue &Q);
bool isEmpty(queue Q);
bool isFull(queue Q);
void enqueue(queue &Q, const string &nama);
void dequeue(queue &Q);
void viewQueue(queue Q);
void clearQueue(queue &Q);
#endif
```

**`queue.cpp`**

```cpp
#include "queue.h"

void createQueue(queue &Q){
    Q.head = NULL;
    Q.tail = NULL;
}

bool isEmpty(queue Q){
    return (Q.head == NULL && Q.tail == NULL);
}

bool isFull(queue Q){
    Node *nodeBantu = Q.head;
    int count = 0;
    while(nodeBantu != NULL){
        count++;
        nodeBantu = nodeBantu->next;
    }
    return (count >= MaxQueue);
}

void enqueue(queue &Q, const string &nama){
    if(isEmpty(Q)){
        Node *nodeBaru = new Node{nama, NULL};
        Q.head = nodeBaru;
        Q.tail = nodeBaru;
    }else {
        Node *nodeBantu = new Node{nama, NULL};
        Q.tail->next = nodeBantu;
        Q.tail = nodeBantu;
    }
}

void dequeue(queue &Q){
    if(isEmpty(Q)){
        cout << "Queue kosong!" << endl;
    } else {
        Node *nodeHapus = Q.head;
        Q.head = Q.head->next;
        if(Q.head == NULL){
            Q.tail = NULL;
        }
        delete nodeHapus;
    }
}

void viewQueue(queue Q){
    if(isEmpty(Q)){
        cout << "Queue kosong!" << endl;
    } else {
        Node *nodeBantu = Q.head;
        while(nodeBantu != NULL){
            cout << "Nama : " << nodeBantu->nama << " ";
            nodeBantu = nodeBantu->next;
        }
        cout << endl;
    }
}

void clearQueue(queue &Q){
    while(!isEmpty(Q)){
        dequeue(Q);
    }
}
```

**`main.cpp`**

```cpp
#include "queue.h"
#include <iostream>
using namespace std;

int main (){
    queue Q;
    createQueue(Q);

    enqueue(Q, "Dominic");
    enqueue(Q, "Torr");
    enqueue(Q, "Retto");
    enqueue(Q, "Letty");
    enqueue(Q, "Brian");
    enqueue(Q, "Mia");
    cout << "Isi Queue sebelum di dequeue: " << endl;
    viewQueue(Q);
    dequeue(Q);
    dequeue(Q);
    dequeue(Q);
    dequeue(Q);
    cout << "Isi Queue setelah di dequeue: " << endl;
    viewQueue(Q);
    return 0;
}
```

Program ini membuat queue dengan representasi linked list, di mana setiap elemen berupa node yang menyimpan nama dan penunjuk next, sedangkan queue dipegang oleh pointer head (depan) dan tail (belakang) dan dianggap kosong kalau keduanya NULL. Setelah dibuat lewat createQueue, enqueue menambahkan node baru di belakang dengan mengaitkan next dari tail lama ke node baru lalu memindahkan tail, sementara dequeue menghapus node di depan dengan memajukan head dan mengembalikan tail ke NULL kalau queue jadi kosong. Di main, enam nama (Dominic sampai Mia) dimasukkan lalu ditampilkan dengan viewQueue, kemudian dequeue dipanggil empat kali sehingga empat nama terdepan keluar lebih dulu sesuai prinsip FIFO dan tersisa Brian dan Mia. Fungsi clearQueue dan isFull melengkapi program untuk mengosongkan queue dan mengecek batas MaxQueue sebesar 20.

## Guided 2

### 2. Guided Queue Representasi Array

**`queue.h`**

```cpp
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

struct queue {
    string nama[MAKSIMAL];
    int head;
    int tail;
};

bool isFull(queue Q);
bool isEmpty(queue Q);
void CreateQueue(queue &Q);
void enQueue(queue &Q, const string &nama);
void deQueue(queue &Q);
void viewQueue(queue Q);
void clearQueue(queue &Q);

#endif
```

**`queue.cpp`**

```cpp
#include "queue.h"
#include <iostream>

using namespace std;

bool isEmpty(queue Q){
    if(Q.head == -1 && Q.tail == -1){
        return true;
    } else {
        return false;
    }
}

bool isFull(queue Q){
    if(Q.tail == MAKSIMAL - 1){
        return true;
    } else {
        return false;
    }
}

void CreateQueue(queue &Q){
    Q.head = -1;
    Q.tail = -1;
}

void enQueue(queue &Q, string nama){
    if(isFull(Q) == true){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmpty(Q) == true){
            Q.head = Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.nama[Q.tail] = nama;
        cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
    }
}

void deQueue(queue &Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
        for(int i = 0; i < Q.tail; i++){
            Q.nama[i] = Q.nama[i+1];
        }
        Q.tail--;
        if(Q.tail < 0){
            Q.head = -1;
            Q.tail = -1;
        }
    }
}

void viewQueue(queue Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        for(int i = Q.head; i <= Q.tail; i++){
            cout << i - Q.head + 1 << ". " << Q.nama[i] << endl;
        }
    }
    cout << endl;
}
```

**`main.cpp`**

```cpp
#include "queue.h"
#include <iostream>

using namespace std;

int main(){
    queue Q;

    CreateQueue(Q);
    enQueue(Q, "Dimas");
    enQueue(Q, "Arvin");
    enQueue(Q, "Rizal");
    enQueue(Q, "Hafizh");
    enQueue(Q, "Fathur");
    enQueue(Q, "Daffa");
    cout << endl;

    cout << "--- Isi Queue Setelah enQueue ---" << endl;
    viewQueue(Q);
    cout << endl;

    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    cout << endl;

    cout << "--- Isi Queue Setelah deQueue ---" << endl;
    viewQueue(Q);

    return 0;
}
```
Program ini membuat queue dengan representasi array berukuran maksimal 5 (MAKSIMAL), di mana nama disimpan dalam array dan dua penanda head serta tail yang bernilai -1 saat queue kosong. Setelah dibuat lewat CreateQueue, enQueue menambahkan nama di posisi tail yang dimajukan satu langkah (kalau masih kosong, head dan tail langsung diset ke 0), sedangkan queue dianggap penuh kalau tail sudah mencapai indeks terakhir sehingga data berikutnya ditolak dengan pesan penuh. Pada deQueue, head tetap diam di indeks 0: semua elemen digeser maju satu langkah untuk menimpa elemen terdepan lalu tail dimundurkan, dan kalau tail jadi kurang dari 0 maka head dan tail dikembalikan ke -1 (kosong). Di main, enam nama dimasukkan sehingga Daffa gagal masuk karena queue sudah penuh oleh lima nama pertama, lalu viewQueue menampilkannya, kemudian deQueue dipanggil empat kali sehingga empat nama terdepan keluar lebih dulu sesuai prinsip FIFO dan tersisa Fathur saja. Mekanisme ini sesuai Alternatif 1 (head diam, tail bergerak), yang mudah dipahami tapi kurang efisien karena setiap dequeue butuh pergeseran elemen.

## Unguided

### 1.  Soal 1 - Alternatif 1: `Head` Diam dan `Tail` Bergerak 

**`queue.h`**

```cpp
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAX = 5;

typedef int infotype;

struct Queue {
    infotype info[MAX];
    int head;
    int tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif

```

**`queue.cpp`**

```cpp
#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return Q.head == -1 && Q.tail == -1;
}

bool isFullQueue(Queue Q) {
    return Q.tail == MAX - 1;
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh" << endl;
        return;
    }
    if (isEmptyQueue(Q)) {
        Q.head = 0;
        Q.tail = 0;
    } else {
        Q.tail++;
    }
    Q.info[Q.tail] = x;
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    for (int i = Q.head; i < Q.tail; i++) {
        Q.info[i] = Q.info[i + 1];
    }
    Q.tail--;
    if (Q.tail < Q.head) {
        Q.head = -1;
        Q.tail = -1;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << " \t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue" << endl;
        return;
    }
    for (int i = Q.head; i <= Q.tail; i++) {
        cout << Q.info[i] << " ";
    }
    cout << endl;
}

```

**`main.cpp`**

```cpp
#include "queue.h"

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q); printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);

    return 0;
}

```

### 2. Soal 2 - Alternatif 2: `Head` dan `Tail` Bergerak

**`queue.h`**

```cpp
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAX = 5;

typedef int infotype;

struct Queue {
    infotype info[MAX];
    int head;
    int tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```

**`queue.cpp`**

```cpp
#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return Q.head == -1 && Q.tail == -1;
}

bool isFullQueue(Queue Q) {
    return Q.head == 0 && Q.tail == MAX - 1;
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh" << endl;
        return;
    }
    if (isEmptyQueue(Q)) {
        Q.head = 0;
        Q.tail = 0;
    } else {
        if (Q.tail == MAX - 1) {
            int n = Q.tail - Q.head + 1;
            for (int i = 0; i < n; i++) {
                Q.info[i] = Q.info[Q.head + i];
            }
            Q.head = 0;
            Q.tail = n - 1;
        }
        Q.tail++;
    }
    Q.info[Q.tail] = x;
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    if (Q.head == Q.tail) {
        Q.head = -1;
        Q.tail = -1;
    } else {
        Q.head++;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << " \t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue" << endl;
        return;
    }
    for (int i = Q.head; i <= Q.tail; i++) {
        cout << Q.info[i] << " ";
    }
    cout << endl;
}

```

**`main.cpp`**

```cpp
#include "queue.h"

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q); printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);

    return 0;
}
```

### 3. Soal 3 - Alternatif 3: `Head` dan `Tail` Berputar

**`queue.h`**

```cpp
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAX = 5;

typedef int infotype;

struct Queue {
    infotype info[MAX];
    int head;
    int tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif

```

**`queue.cpp`**

```cpp
#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return Q.head == -1 && Q.tail == -1;
}

bool isFullQueue(Queue Q) {
    return !isEmptyQueue(Q) && (Q.tail + 1) % MAX == Q.head;
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh" << endl;
        return;
    }
    if (isEmptyQueue(Q)) {
        Q.head = 0;
        Q.tail = 0;
    } else {
        Q.tail = (Q.tail + 1) % MAX;
    }
    Q.info[Q.tail] = x;
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    if (Q.head == Q.tail) {
        Q.head = -1;
        Q.tail = -1;
    } else {
        Q.head = (Q.head + 1) % MAX;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << " \t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue" << endl;
        return;
    }
    int n = (Q.tail - Q.head + MAX) % MAX + 1;
    int i = Q.head;
    for (int k = 0; k < n; k++) {
        cout << Q.info[i] << " ";
        i = (i + 1) % MAX;
    }
    cout << endl;
}

```

**`main.cpp`**

```cpp
#include "queue.h"

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q); printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);

    return 0;
}

```

#### Output Unguided

![Screenshot Output Unguided 1](Output/S1.png)

Pake Alternatif 1 yaitu head diam di indeks 0 dan tail bergerak. Queue berupa array berukuran 5 dengan head dan tail bernilai -1 saat kosong. Enqueue memajukan tail lalu menyimpan data, sedangkan dequeue menggeser semua elemen maju satu langkah dan memundurkan tail. Queue penuh kalau tail sudah di indeks terakhir. Cara ini sederhana tapi kurang efisien karena ada pergeseran di setiap dequeue.

![Screenshot Output Unguided 2](Output/S2.png)

Pake Alternatif 2, yaitu head dan tail sama-sama bergerak. Dequeue cukup memajukan head tanpa menggeser elemen, jadi lebih efisien. Konsekuensinya bisa muncul penuh semu, yaitu tail sudah di indeks terakhir padahal bagian depan array kosong. Karena itu elemen baru digeser ke depan di enqueue, hanya kalau tail sudah mencapai indeks terakhir. Queue benar-benar penuh kalau head = 0 dan tail = MAX - 1.

![Screenshot Output Unguided 3](Output/S3.png)

Pake Alternatif 3, yaitu head dan tail berputar (circular buffer). Setelah indeks terakhir, keduanya kembali ke indeks 0 lewat operasi modulo (% MAX), jadi tidak perlu pergeseran dan tidak ada penuh semu. Queue penuh kalau (tail + 1) % MAX == head. Cara ini paling efisien dari ketiga alternatif.

## Kesimpulan

Dari praktikum ini saya jadi lebih paham cara kerja Queue dan prinsip FIFO, yaitu data yang pertama masuk akan keluar lebih dulu. Saya belajar membuat Queue dengan representasi linked list dan array, mulai dari createQueue, enqueue, dequeue, sampai menampilkan isinya dengan viewQueue atau printInfo. Saya juga memahami peran head dan tail sebagai penanda ujung depan dan belakang antrean, serta bagaimana keduanya harus dijaga tetap benar, termasuk saat queue kosong. Pada representasi array, saya membandingkan tiga alternatif: Alternatif 1 sederhana tapi kurang efisien karena ada pergeseran di setiap dequeue, Alternatif 2 lebih efisien tapi bisa mengalami penuh semu, dan Alternatif 3 dengan circular buffer paling efisien karena tidak butuh pergeseran. Sementara itu, linked list tidak punya batas jumlah elemen tapi memori harus dikelola sendiri. Melalui praktikum ini, saya dapat lebih memahami penerapan Queue dalam program C++.

## Referensi

[1] Laboratorium Informatika. (t.t.). Modul 10: Tree (Bagian Pertama). Modul Praktikum Struktur Data. Fakultas Informatika, Telkom University.

[2] OpenDSA. (t.t.). Binary Search Trees. https://opendsa-server.cs.vt.edu/ODSA/Books/CS2/html/BST.html

[3] GeeksforGeeks. (t.t.). Binary Search Tree. https://www.geeksforgeeks.org/dsa/binary-search-tree-data-structure/

[4] Programiz. (t.t.). Binary Search Tree (BST). https://www.programiz.com/dsa/binary-search-tree