#ifndef UPDATETUBES_H_INCLUDED
#define UPDATETUBES_H_INCLUDED

#include <iostream>
using namespace std;

//SINGLE LINKED LIST (Rak Bahan)
struct ElmBahan {
    string namaBahan;
    int harga;
    ElmBahan* next;
};

struct ListBahan {
    ElmBahan* first;
};

//DOUBLE LINKED LIST (Buku Resep & Recap Harian)
struct ElmResep {
    string namaMenu;
    string toppingUtama;
    string deskripsi;
    ElmResep* next;
    ElmResep* prev;
};

struct ListResep {
    ElmResep* first;
    ElmResep* last;
};

// DLL untuk Recap Transaksi & Rating Pelanggan
struct ElmRecap {
    string namaPelanggan;
    string pesanan;
    int rating;
    int pendapatan;
    ElmRecap* next;
    ElmRecap* prev;
};

struct ListRecap {
    ElmRecap* first;
    ElmRecap* last;
};

//MULTI LINKED LIST (1 Pizza -> List Topping)
struct ElmTopping {
    string namaTopping;
    ElmTopping* next;
};

// Parent: Pizza yang sedang diracik
struct ElmPizza {
    string statusOven;
    int jumlahPotong;
    ElmTopping* firstTopping;
    ElmPizza* next;
};

struct ListPizza {
    ElmPizza* first;
};

//QUEUE
struct ElmPelanggan {
    string namaPelanggan;
    string targetMenu;
    string targetTopping;
    string targetKematangan;
    int targetPotong;
    ElmPelanggan* next;
};

struct QueuePelanggan {
    ElmPelanggan* head;
    ElmPelanggan* tail;
};

//STACK Tumpukan Box & Stack Undo Topping
struct ElmBox {
    int nomorBox;
    ElmBox* next;
};

struct StackBox {
    ElmBox* top;
};

struct ElmUndo {
    string namaTopping;
    ElmUndo* next;
};

struct StackUndo {
    ElmUndo* top;
};


//SLL Bahan
void createListBahan(ListBahan &L);
void insertBahan(ListBahan &L, string nama, int harga);
void showBahan(ListBahan L);
string getNamaBahanByIndex(ListBahan L, int index);

// Primitif DLL Resep
void createListResep(ListResep &L);
void insertResep(ListResep &L, string menu, string toppingUtama, string desc);
void showDaftarMenu(ListResep L);
ElmResep* getResepByIndex(ListResep L, int index);
void bukaBukuResep(ListResep L);

// Primitif DLL Recap & Rating
void createListRecap(ListRecap &L);
void insertRecap(ListRecap &L, string nama, string pesanan, int rating, int pendapatan);
void tampilkanRecapHarian(ListRecap L, int totalUang);

// Primitif MLL Pizza (1 Pizza Utuh)
void createPizzaKosong(ListPizza &P);
void tambahToppingKePizza(ListPizza &P, string namaTopping);
void hapusToppingTerakhir(ListPizza &P);
void tampilkanVisualPizza(ListPizza P);
void resetPizza(ListPizza &P);

// Primitif Stack Undo
void createStackUndo(StackUndo &U);
bool isStackUndoEmpty(StackUndo U);
void pushUndo(StackUndo &U, string namaTopping);
void popUndo(StackUndo &U, string &namaTopping);
void clearStackUndo(StackUndo &U);

// Primitif Queue Pelanggan
void createQueue(QueuePelanggan &Q);
bool isQueueEmpty(QueuePelanggan Q);
void enqueuePelanggan(QueuePelanggan &Q, string nama, string menu, string topping, string kematangan, int potong);
void dequeuePelanggan(QueuePelanggan &Q, ElmPelanggan &pelangganKeluar);

// Primitif Stack Box
void createStack(StackBox &S);
bool isStackEmpty(StackBox S);
void pushBox(StackBox &S, int nomor);
void popBox(StackBox &S, int &nomorBoxKeluar);

// Animasi & Evaluasi
void jedaWaktu(int tingkatJeda);
void animasiLoadingOven(int pilihanWaktu);
int hitungSkorPesanan(ListPizza P, ElmPelanggan target, string &alasanSalah);


#endif // UPDATETUBES_H_INCLUDED
