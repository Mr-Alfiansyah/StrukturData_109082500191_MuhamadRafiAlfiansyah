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

**`bst.h`**

```cpp
#ifndef BST_H
#define BST_H
#define Nil NULL
#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST {
    int angka;
    node left, right;
};
typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);

#endif
```

**`bst.cpp`**

```cpp
#include "bst.h"

#include <iostream>
#include <string>

using namespace std;

bool isEmpty(BinTree tree)
{
    return tree == nullptr;
}

void createTree(BinTree &tree)
{
    tree = nullptr;
}

node alokasi(int angka)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angka;
    nodeBaru->left = nullptr;
    nodeBaru->right = nullptr;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == nullptr)
    {
        tree = nodeBaru;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
    else
    {
        dealokasi(nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    node current = tree;
    node parent = nullptr;
    while (current != nullptr && current->angka != angkaCari)
    {
        parent = current;
        current = angkaCari < current->angka ? current->left : current->right;
    }

    if (current == nullptr)
    {
        cout << "Data tidak ditemukan" << endl;
        return;
    }

    cout << "Data ditemukan didalam tree!" << endl;
    cout << "Data Angka : " << current->angka << endl;
    cout << "Parent : " << (parent == nullptr ? string("- (node root)") : to_string(parent->angka)) << endl;

    node sibling = nullptr;
    if (parent != nullptr)
    {
        sibling = parent->left == current ? parent->right : parent->left;
    }
    cout << "Sibling : " << (sibling == nullptr ? "-" : to_string(sibling->angka)) << endl;
    cout << "Child kiri : " << (current->left == nullptr ? "-" : to_string(current->left->angka)) << endl;
    cout << "Child kanan : " << (current->right == nullptr ? "-" : to_string(current->right->angka)) << endl;
}

void preOrder(BinTree tree)
{
    if (tree == nullptr)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{
    if (tree == nullptr)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{
    if (tree == nullptr)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == nullptr)
    {
        return false;
    }
    if (angka < tree->angka)
    {
        return deleteNode(tree->left, angka);
    }
    if (angka > tree->angka)
    {
        return deleteNode(tree->right, angka);
    }

    node removed = tree;
    if (tree->left == nullptr)
    {
        tree = tree->right;
    }
    else if (tree->right == nullptr)
    {
        tree = tree->left;
    }
    else
    {
        node successor = mostLeft(tree->right);
        tree->angka = successor->angka;
        return deleteNode(tree->right, successor->angka);
    }
    dealokasi(removed);
    return true;
}

node mostRight(BinTree tree)
{
    if (tree == nullptr)
    {
        return nullptr;
    }
    while (tree->right != nullptr)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    if (tree == nullptr)
    {
        return nullptr;
    }
    while (tree->left != nullptr)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == nullptr)
    {
        return;
    }
    deleteTree(tree->left);
    deleteTree(tree->right);
    dealokasi(tree);
    tree = nullptr;
}

int size(BinTree tree)
{
    if (tree == nullptr)
    {
        return 0;
    }
    return 1 + size(tree->left) + size(tree->right);
}

int height(BinTree tree)
{
    if (tree == nullptr)
    {
        return -1;
    }
    int leftHeight = height(tree->left);
    int rightHeight = height(tree->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}
```

**`main.cpp`**

```cpp
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;
    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            break;
        case 2:
            if (isEmpty(tree))
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                cout << (deleteNode(tree, angka) ? "Data berhasil dihapus!" : "Data tidak ditemukan!") << endl;
            }
            break;
        case 3:
            if (isEmpty(tree))
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            break;
        case 4:
            if (isEmpty(tree)) cout << "Tree kosong!" << endl;
            else { cout << "PreOrder : "; preOrder(tree); cout << endl; }
            break;
        case 5:
            if (isEmpty(tree)) cout << "Tree kosong!" << endl;
            else { cout << "InOrder : "; inOrder(tree); cout << endl; }
            break;
        case 6:
            if (isEmpty(tree)) cout << "Tree kosong!" << endl;
            else { cout << "PostOrder : "; postOrder(tree); cout << endl; }
            break;
        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            break;
        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            break;
        case 9:
            if (mostRight(tree) == nullptr) cout << "Tree kosong!" << endl;
            else cout << "Mostright : " << mostRight(tree)->angka << endl;
            break;
        case 10:
            if (mostLeft(tree) == nullptr) cout << "Tree kosong!" << endl;
            else cout << "Mostleft : " << mostLeft(tree)->angka << endl;
            break;
        case 11:
            deleteTree(tree);
            cout << "Seluruh tree berhasil dihapus!" << endl;
            break;
        case 0:
            cout << "Keluar dari program..." << endl;
            break;
        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }
        cout << endl;
    } while (pilih != 0);

    deleteTree(tree);
    return 0;
}
```

Program ini membuat queue dengan representasi linked list, di mana setiap elemen berupa node yang menyimpan nama dan penunjuk next, sedangkan queue dipegang oleh pointer head (depan) dan tail (belakang) dan dianggap kosong kalau keduanya NULL. Setelah dibuat lewat createQueue, enqueue menambahkan node baru di belakang dengan mengaitkan next dari tail lama ke node baru lalu memindahkan tail, sementara dequeue menghapus node di depan dengan memajukan head dan mengembalikan tail ke NULL kalau queue jadi kosong. Di main, enam nama (Dominic sampai Mia) dimasukkan lalu ditampilkan dengan viewQueue, kemudian dequeue dipanggil empat kali sehingga empat nama terdepan keluar lebih dulu sesuai prinsip FIFO dan tersisa Brian dan Mia. Fungsi clearQueue dan isFull melengkapi program untuk mengosongkan queue dan mengecek batas MaxQueue sebesar 20.

## Unguided

### 1.  ADT Binary Search Tree

**`bstree.h`**

```cpp
#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL
#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node
{
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

#endif

```

**`bstree.cpp`**

```cpp
#include "bstree.h"

address alokasi(infotype x)
{
    address nodeBaru = new Node;
    nodeBaru->info = x;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
    
}

address findNode(infotype x, address root)
{
    if (root == Nil || root->info == x)
    {
        return root;
    }
    if (x < root->info)
    {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void printInorder(address root)
{
    if (root == Nil)
    {
        return;
    }
    printInorder(root->left);
    cout << root->info << " - ";
    printInorder(root->right);
}


```

**`main.cpp`**

```cpp
#include <iostream>
#include "bstree.h"

using namespace std;

int main()
{
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    cout << endl;
    return 0;
}

```

### 2. Fungsi Rekursif untuk BST

**`bstree.h`**

```cpp
#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL
#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node
{
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

#endif

```

**`bstree.cpp`**

```cpp
#include "bstree.h"

address alokasi(infotype x)
{
    address nodeBaru = new Node;
    nodeBaru->info = x;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
   
}

address findNode(infotype x, address root)
{
    if (root == Nil || root->info == x)
    {
        return root;
    }
    if (x < root->info)
    {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void printInorder(address root)
{
    if (root == Nil)
    {
        return;
    }
    printInorder(root->left);
    cout << root->info << " - ";
    printInorder(root->right);
}

int hitungJumlahNode(address root)
{
    if (root == Nil)
    {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    
    start = start + root->info;
    start = hitungTotalInfo(root->left, start);
    start = hitungTotalInfo(root->right, start);
    return start;
}

int hitungKedalaman(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return (kiri > kanan) ? kiri : kanan;
}

```

**`main.cpp`**

```cpp
#include <iostream>
#include "bstree.h"

using namespace std;

int main()
{
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;
    return 0;
}

```

### 3. Traversal Preorder dan Postorder

**`bstree.h`**

```cpp
#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL
#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node
{
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
void printPreorder(address root);
void printPostorder(address root);

#endif

```

**`bstree.cpp`**

```cpp
#include "bstree.h"

address alokasi(infotype x)
{
    address nodeBaru = new Node;
    nodeBaru->info = x;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root)
{
    if (root == Nil || root->info == x)
    {
        return root;
    }
    if (x < root->info)
    {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void printInorder(address root)
{
    if (root == Nil)
    {
        return;
    }
    printInorder(root->left);
    cout << root->info << " - ";
    printInorder(root->right);
}

void printPreorder(address root)
{
    if (root == Nil)
    {
        return;
    }
    cout << root->info << " - ";
    printPreorder(root->left);
    printPreorder(root->right);
}

void printPostorder(address root)
{
    if (root == Nil)
    {
        return;
    }
    printPostorder(root->left);
    printPostorder(root->right);
    cout << root->info << " - ";
}

```

**`main.cpp`**

```cpp
#include <iostream>
#include "bstree.h"

using namespace std;

int main()
{
    address root = Nil;
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Pre-order  : ";
    printPreorder(root);
    cout << endl;
    cout << "Post-order : ";
    printPostorder(root);
    cout << endl;
    return 0;
}


```

#### Output Unguided

![Screenshot Output Unguided 1](Output/SS1.png)

Pake Alternatif 1 yaitu head diam di indeks 0 dan tail bergerak. Queue berupa array berukuran 5 dengan head dan tail bernilai -1 saat kosong. Enqueue memajukan tail lalu menyimpan data, sedangkan dequeue menggeser semua elemen maju satu langkah dan memundurkan tail. Queue penuh kalau tail sudah di indeks terakhir. Cara ini sederhana tapi kurang efisien karena ada pergeseran di setiap dequeue.

![Screenshot Output Unguided 2](Output/SS2.png)

Pake Alternatif 2, yaitu head dan tail sama-sama bergerak. Dequeue cukup memajukan head tanpa menggeser elemen, jadi lebih efisien. Konsekuensinya bisa muncul penuh semu, yaitu tail sudah di indeks terakhir padahal bagian depan array kosong. Karena itu elemen baru digeser ke depan di enqueue, hanya kalau tail sudah mencapai indeks terakhir. Queue benar-benar penuh kalau head = 0 dan tail = MAX - 1.

![Screenshot Output Unguided 3](Output/SS3.png)

Pake Alternatif 3, yaitu head dan tail berputar (circular buffer). Setelah indeks terakhir, keduanya kembali ke indeks 0 lewat operasi modulo (% MAX), jadi tidak perlu pergeseran dan tidak ada penuh semu. Queue penuh kalau (tail + 1) % MAX == head. Cara ini paling efisien dari ketiga alternatif.

## Kesimpulan

Dari praktikum ini saya jadi lebih paham cara kerja Queue dan prinsip FIFO, yaitu data yang pertama masuk akan keluar lebih dulu. Saya belajar membuat Queue dengan representasi linked list dan array, mulai dari createQueue, enqueue, dequeue, sampai menampilkan isinya dengan viewQueue atau printInfo. Saya juga memahami peran head dan tail sebagai penanda ujung depan dan belakang antrean, serta bagaimana keduanya harus dijaga tetap benar, termasuk saat queue kosong. Pada representasi array, saya membandingkan tiga alternatif: Alternatif 1 sederhana tapi kurang efisien karena ada pergeseran di setiap dequeue, Alternatif 2 lebih efisien tapi bisa mengalami penuh semu, dan Alternatif 3 dengan circular buffer paling efisien karena tidak butuh pergeseran. Sementara itu, linked list tidak punya batas jumlah elemen tapi memori harus dikelola sendiri. Melalui praktikum ini, saya dapat lebih memahami penerapan Queue dalam program C++.

## Referensi

[1] Laboratorium Informatika. (t.t.). Modul 10: Tree (Bagian Pertama). Modul Praktikum Struktur Data. Fakultas Informatika, Telkom University.

[2] OpenDSA. (t.t.). Binary Search Trees. https://opendsa-server.cs.vt.edu/ODSA/Books/CS2/html/BST.html

[3] GeeksforGeeks. (t.t.). Binary Search Tree. https://www.geeksforgeeks.org/dsa/binary-search-tree-data-structure/

[4] Programiz. (t.t.). Binary Search Tree (BST). https://www.programiz.com/dsa/binary-search-tree