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
