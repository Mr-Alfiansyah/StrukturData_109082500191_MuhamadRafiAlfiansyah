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
