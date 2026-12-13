#include "tubes.h"

//SLL BAHAN
void createListBahan(ListBahan &L) {
L.first = NULL;
}

void insertBahan(ListBahan &L, string nama, int harga) {
ElmBahan* baru = new ElmBahan;
baru->namaBahan = nama;
baru->harga = harga;
baru->next = NULL;

if (L.first == NULL) {
    L.first = baru;
} else {
    ElmBahan* temp = L.first;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = baru;
}
}

void showBahan(ListBahan L) {
ElmBahan* temp = L.first;
int i = 1;
cout << "\n--- RAK BAHAN (SLL) ---" << endl;
while (temp != NULL) {
cout << i << ". " << temp->namaBahan << " ($" << temp->harga << ")" << endl;
temp = temp->next;
i++;
}
}

string getNamaBahanByIndex(ListBahan L, int index) {
ElmBahan* temp = L.first;
int i = 1;
while (temp != NULL) {
if (i == index) {
return temp->namaBahan;
}
temp = temp->next;
i++;
}
return "";
}

//DLL BUKU RESEP
void createListResep(ListResep &L) {
L.first = NULL;
L.last = NULL;
}

void insertResep(ListResep &L, string menu, string toppingUtama, string desc) {
ElmResep* baru = new ElmResep;
baru->namaMenu = menu;
baru->toppingUtama = toppingUtama;
baru->deskripsi = desc;
baru->next = NULL;
baru->prev = NULL;

if (L.first == NULL) {
    L.first = baru;
    L.last = baru;
} else {
    baru->prev = L.last;
    L.last->next = baru;
    L.last = baru;
}
}

void showDaftarMenu(ListResep L) {
ElmResep* temp = L.first;
int i = 1;
cout << "\n--- DAFTAR MENU PIZZA (DLL) ---" << endl;
while (temp != NULL) {
cout << i << ". " << temp->namaMenu << " (Topping Utama: " << temp->toppingUtama << ")" << endl;
temp = temp->next;
i++;
}
}

ElmResep* getResepByIndex(ListResep L, int index) {
ElmResep* temp = L.first;
int i = 1;
while (temp != NULL) {
if (i == index) {
return temp;
}
temp = temp->next;
i++;
}
return NULL;
}

void bukaBukuResep(ListResep L) {
if (L.first == NULL) return;
ElmResep* curr = L.first;
char pilihan;
do {
cout << "\n===============================" << endl;
cout << "BUKU RESEP (DLL)" << endl;
cout << "Menu : " << curr->namaMenu << endl;
cout << "Info : " << curr->deskripsi << endl;
cout << "===============================" << endl;
cout << "[N] Next | [P] Prev | [X] Tutup Buku : ";
cin >> pilihan;

    if ((pilihan == 'N' || pilihan == 'n') && curr->next != NULL) {
        curr = curr->next;
    } else if ((pilihan == 'P' || pilihan == 'p') && curr->prev != NULL) {
        curr = curr->prev;
    }
} while (pilihan != 'X' && pilihan != 'x');
}

//DLL RECAP & RATING HARIAN
void createListRecap(ListRecap &L) {
L.first = NULL;
L.last = NULL;
}

void insertRecap(ListRecap &L, string nama, string pesanan, int rating, int pendapatan) {
ElmRecap* baru = new ElmRecap;
baru->namaPelanggan = nama;
baru->pesanan = pesanan;
baru->rating = rating;
baru->pendapatan = pendapatan;
baru->next = NULL;
baru->prev = NULL;

if (L.first == NULL) {
    L.first = baru;
    L.last = baru;
} else {
    baru->prev = L.last;
    L.last->next = baru;
    L.last = baru;
}
}

void tampilkanRecapHarian(ListRecap L, int totalUang) {
cout << "\n=========================================" << endl;
cout << "      LAPORAN RECAP & RATING HARIAN      " << endl;
cout << "=========================================" << endl;

if (L.first == NULL) {
    cout << "Belum ada pelanggan yang dilayani hari ini." << endl;
    return;
}

ElmRecap* temp = L.first;
int jumlahCust = 0;
int totalRating = 0;
int no = 1;

while (temp != NULL) {
    cout << no << ". Pelanggan : " << temp->namaPelanggan << endl;
    cout << "   Pesanan   : " << temp->pesanan << endl;
    cout << "   Rating    : " << temp->rating << "/5 Bintang" << endl;
    cout << "   Pemasukan : $" << temp->pendapatan << endl;
    cout << "-----------------------------------------" << endl;
    jumlahCust++;
    totalRating += temp->rating;
    temp = temp->next;
    no++;
}

double rataRating = (double)totalRating / jumlahCust;
cout << "Total Pelanggan Dilayani : " << jumlahCust << " orang" << endl;
cout << "Rata-rata Rating Toko    : " << rataRating << " / 5.0" << endl;
cout << "Total Pemasukan Hari Ini : $" << totalUang << endl;
cout << "=========================================" << endl;
}

//MLL PIZZA (1 PIZZA UTUH)
void createPizzaKosong(ListPizza &P) {
ElmPizza* pBaru = new ElmPizza;
pBaru->statusOven = "Belum Dipanggang";
pBaru->jumlahPotong = 0;
pBaru->firstTopping = NULL;
pBaru->next = NULL;
P.first = pBaru;
}

void tambahToppingKePizza(ListPizza &P, string namaTopping) {
if (P.first == NULL) return;

ElmTopping* tBaru = new ElmTopping;
tBaru->namaTopping = namaTopping;
tBaru->next = NULL;

if (P.first->firstTopping == NULL) {
    P.first->firstTopping = tBaru;
} else {
    ElmTopping* tempT = P.first->firstTopping;
    while (tempT->next != NULL) {
        tempT = tempT->next;
    }
    tempT->next = tBaru;
}
}

void hapusToppingTerakhir(ListPizza &P) {
if (P.first == NULL || P.first->firstTopping == NULL) return;

if (P.first->firstTopping->next == NULL) {
    delete P.first->firstTopping;
    P.first->firstTopping = NULL;
} else {
    ElmTopping* prev = NULL;
    ElmTopping* curr = P.first->firstTopping;
    while (curr->next != NULL) {
        prev = curr;
        curr = curr->next;
    }
    prev->next = NULL;
    delete curr;
}
}

void tampilkanVisualPizza(ListPizza P) {
if (P.first == NULL) return;

cout << "\n+--------------------------------------------------------+" << endl;
cout << "| KONDISI PIZZA (Status: " << P.first->statusOven << " | Potong: " << P.first->jumlahPotong << ") |" << endl;
cout << "+--------------------------------------------------------+" << endl;
cout << "Daftar Topping di Pizza: ";

ElmTopping* t = P.first->firstTopping;
if (t == NULL) {
    cout << "[Adonan Polos / Kosong]";
}
while (t != NULL) {
    cout << t->namaTopping;
    if (t->next != NULL) cout << ", ";
    t = t->next;
}
cout << "\n+--------------------------------------------------------+\n" << endl;
}

void resetPizza(ListPizza &P) {
if (P.first == NULL) return;

ElmTopping* t = P.first->firstTopping;
while (t != NULL) {
    ElmTopping* hapus = t;
    t = t->next;
    delete hapus;
}
P.first->firstTopping = NULL;
P.first->statusOven = "Belum Dipanggang";
P.first->jumlahPotong = 0;
}

//STACK UNDO TOPPING
void createStackUndo(StackUndo &U) {
U.top = NULL;
}

bool isStackUndoEmpty(StackUndo U) {
return U.top == NULL;
}

void pushUndo(StackUndo &U, string namaTopping) {
ElmUndo* baru = new ElmUndo;
baru->namaTopping = namaTopping;
baru->next = U.top;
U.top = baru;
}

void popUndo(StackUndo &U, string &namaTopping) {
if (!isStackUndoEmpty(U)) {
ElmUndo* hapus = U.top;
namaTopping = hapus->namaTopping;
U.top = U.top->next;
delete hapus;
}
}

void clearStackUndo(StackUndo &U) {
string t;
while (!isStackUndoEmpty(U)) {
popUndo(U, t);
}
}

//QUEUE PELANGGAN
void createQueue(QueuePelanggan &Q) {
Q.head = NULL;
Q.tail = NULL;
}

bool isQueueEmpty(QueuePelanggan Q) {
return Q.head == NULL;
}

void enqueuePelanggan(QueuePelanggan &Q, string nama, string menu, string topping, string kematangan, int potong) {
ElmPelanggan* baru = new ElmPelanggan;
baru->namaPelanggan = nama;
baru->targetMenu = menu;
baru->targetTopping = topping;
baru->targetKematangan = kematangan;
baru->targetPotong = potong;
baru->next = NULL;

if (isQueueEmpty(Q)) {
    Q.head = baru;
    Q.tail = baru;
} else {
    Q.tail->next = baru;
    Q.tail = baru;
}
}

void dequeuePelanggan(QueuePelanggan &Q, ElmPelanggan &pelangganKeluar) {
if (!isQueueEmpty(Q)) {
ElmPelanggan* hapus = Q.head;
pelangganKeluar = *hapus;
Q.head = Q.head->next;
if (Q.head == NULL) {
Q.tail = NULL;
}
delete hapus;
}
}

//STACK BOX
void createStack(StackBox &S) {
S.top = NULL;
}

bool isStackEmpty(StackBox S) {
return S.top == NULL;
}

void pushBox(StackBox &S, int nomor) {
ElmBox* baru = new ElmBox;
baru->nomorBox = nomor;
baru->next = S.top;
S.top = baru;
}

void popBox(StackBox &S, int &nomorBoxKeluar) {
if (!isStackEmpty(S)) {
ElmBox* hapus = S.top;
nomorBoxKeluar = hapus->nomorBox;
S.top = S.top->next;
delete hapus;
}
}

//LOADING BAR OVEN

void jedaWaktu(int tingkatJeda) {
for (volatile long i = 0; i < tingkatJeda * 40000000L; i++) {
}
}

void animasiLoadingOven(int pilihanWaktu) {
int batasBar;
string labelAkhir;

if (pilihanWaktu == 1) {
    batasBar = 14;
    labelAkhir = "Matang (Standar Empuk & Juicy)!";
} else {
    batasBar = 20;
    labelAkhir = "Krispy (Panggang Garing & Renyah)!";
}

cout << "\nMemanggang pizza di dalam oven..." << endl;
for (int step = 0; step <= batasBar; step++) {
    cout << "\rOven: [";
    for (int i = 0; i < 20; i++) {
        if (i < step) cout << "#";
        else cout << "-";
    }
    int persen = (step * 100) / 20;
    cout << "] " << persen << "%   ";
    cout.flush();
    jedaWaktu(2);
}
cout << "-> " << labelAkhir << endl;
}

// EVALUASI PESANAN
void tambahAlasan(string &alasan, string teks) {
if (alasan != "") {
alasan += ", ";
}
alasan += teks;
}

int hitungSkorPesanan(ListPizza P, ElmPelanggan target, string &alasanSalah) {
if (P.first == NULL) return 0;
int skor = 0;
alasanSalah = "";

// Kematangan Oven +30
if (P.first->statusOven == target.targetKematangan) {
    skor += 30;
} else {
    tambahAlasan(alasanSalah, "kematangan " + P.first->statusOven + " (seharusnya " + target.targetKematangan + ")");
}

// Jumlah Potongan +20
if (P.first->jumlahPotong == target.targetPotong) {
    skor += 20;
} else {
    tambahAlasan(alasanSalah, "potongan hanya " + to_string(P.first->jumlahPotong) + " (seharusnya " + to_string(target.targetPotong) + ")");
}

//melihat seluruh topping di MLL Pizza
bool adaSaus = false;
bool adaKeju = false;
bool adaToppingUtama = false;
int jumlahSalahAtauDobel = 0;

ElmTopping* t = P.first->firstTopping;
while (t != NULL) {
    if (t->namaTopping == "Saus Tomat") {
        if (adaSaus) {
            jumlahSalahAtauDobel++;
            tambahAlasan(alasanSalah, "Saus Tomat dobel");
        }
        adaSaus = true;
    } else if (t->namaTopping == "Keju Mozzarella") {
        if (adaKeju) {
            jumlahSalahAtauDobel++;
            tambahAlasan(alasanSalah, "Keju Mozzarella dobel");
        }
        adaKeju = true;
    } else if (t->namaTopping == target.targetTopping) {
        if (adaToppingUtama) {
            jumlahSalahAtauDobel++;
            tambahAlasan(alasanSalah, t->namaTopping + " dobel");
        }
        adaToppingUtama = true;
    } else {
        jumlahSalahAtauDobel++;
        tambahAlasan(alasanSalah, "salah tambah " + t->namaTopping);
    }
    t = t->next;
}

//Bahan Dasar Wajib (Saus Tomat + Keju Mozzarella)+20
if (adaSaus && adaKeju) {
    skor += 20;
} else {
    if (!adaSaus) tambahAlasan(alasanSalah, "kurang Saus Tomat");
    if (!adaKeju) tambahAlasan(alasanSalah, "kurang Keju Mozzarella");
}

//Topping Utama Menu +30
if (adaToppingUtama || (target.targetMenu == "Cheese Lover" && adaKeju)) {
    skor += 30;
} else {
    tambahAlasan(alasanSalah, "kurang topping " + target.targetTopping);
}

//jika ada bahan salah atau dobel -15
skor -= (jumlahSalahAtauDobel * 15);
if (skor < 0) {
    skor = 0;
}

return skor;
}
