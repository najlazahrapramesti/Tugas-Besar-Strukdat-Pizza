#include <iostream>
#include "tubes.h"
using namespace std;

int main() {
ListBahan rakBahan;
ListResep bukuResep;
ListRecap recapHarian;
ListPizza mejaPizza;
QueuePelanggan antrean;
StackBox tumpukanBox;
StackUndo riwayatUndo;

createListBahan(rakBahan);
createListResep(bukuResep);
createListRecap(recapHarian);
createPizzaKosong(mejaPizza);
createQueue(antrean);
createStack(tumpukanBox);
createStackUndo(riwayatUndo);

insertBahan(rakBahan, "Saus Tomat", 2);
insertBahan(rakBahan, "Keju Mozzarella", 3);
insertBahan(rakBahan, "Pepperoni", 5);
insertBahan(rakBahan, "Jamur", 4);

insertResep(bukuResep, "Classic Pepperoni", "Pepperoni", "Wajib: Saus Tomat + Keju Mozzarella + Pepperoni. Panggang sesuai kematangan.");
insertResep(bukuResep, "Mushroom Delight", "Jamur", "Wajib: Saus Tomat + Keju Mozzarella + Jamur. Panggang sesuai kematangan.");
insertResep(bukuResep, "Cheese Lover", "Keju Mozzarella", "Wajib: Saus Tomat + Keju Mozzarella saja (tanpa topping lain). Panggang sesuai kematangan.");

for (int i = 1; i <= 5; i++) {
    pushBox(tumpukanBox, i);
}

int totalUang = 0;

cout << "=========================================" << endl;
cout << "   GOOD PIZZA, GREAT PIZZA (POV KASIR)   " << endl;
cout << "=========================================" << endl;

int jumlahCust;
cout << "Berapa pelanggan yang datang mengantre hari ini? ";
cin >> jumlahCust;

for (int i = 1; i <= jumlahCust; i++) {
    string namaCust, kematanganPesanan;
    int idxMenu, pilihanMatang, potongPesanan;

    cout << "\n--- Catat Pesanan Pelanggan ke-" << i << " ---" << endl;
    cout << "Nama Pelanggan : ";
    cin >> namaCust;

    showDaftarMenu(bukuResep);
    cout << "Pilih nomor menu pesanan pelanggan: ";
    cin >> idxMenu;
    ElmResep* resepDipilih = getResepByIndex(bukuResep, idxMenu);
    if (resepDipilih == NULL) {
        resepDipilih = bukuResep.first;
    }

    cout << "\nPilih tingkat kematangan pizza:" << endl;
    cout << "1. Matang (Panggang standar - tekstur empuk & juicy)" << endl;
    cout << "2. Krispy (Panggang lebih lama - tekstur garing & renyah)" << endl;
    cout << "Pilihan (1 / 2): ";
    cin >> pilihanMatang;
    if (pilihanMatang == 2) {
        kematanganPesanan = "Krispy";
    } else {
        kematanganPesanan = "Matang";
    }

    cout << "Jumlah potongan yang diminta (4 / 6 / 8): ";
    cin >> potongPesanan;

    enqueuePelanggan(
        antrean,
        namaCust,
        resepDipilih->namaMenu,
        resepDipilih->toppingUtama,
        kematanganPesanan,
        potongPesanan
    );

    cout << "-> Pesanan " << namaCust << " (" << resepDipilih->namaMenu
         << " | " << kematanganPesanan << " | Potong " << potongPesanan
         << ") masuk antrean!" << endl;
}

while (!isQueueEmpty(antrean)) {
    ElmPelanggan pelangganSaatIni;
    dequeuePelanggan(antrean, pelangganSaatIni);
    resetPizza(mejaPizza);
    clearStackUndo(riwayatUndo);

    cout << "\n=========================================" << endl;
    cout << "[GILIRAN PELANGGAN]: " << pelangganSaatIni.namaPelanggan << endl;
    cout << "Catatan Pesanan    : " << pelangganSaatIni.targetMenu
         << " | Kematangan: " << pelangganSaatIni.targetKematangan
         << " | Potong: " << pelangganSaatIni.targetPotong << endl;
    cout << "=========================================" << endl;

    bool selesaiMasak = false;
    while (!selesaiMasak) {
        cout << "\n--- MEJA DAPUR ---" << endl;
        cout << "1. Buka Buku Resep (DLL)" << endl;
        cout << "2. Tambah Topping ke Pizza (SLL -> MLL)" << endl;
        cout << "3. Undo Topping Terakhir (Pop Stack Undo)" << endl;
        cout << "4. Lihat Kondisi Pizza Saat Ini (MLL)" << endl;
        cout << "5. Lanjut ke Oven, Potong & Bungkus" << endl;
        cout << "Pilih aksi (1-5): ";
        int aksi;
        cin >> aksi;

        if (aksi == 1) {
            bukaBukuResep(bukuResep);
        } else if (aksi == 2) {
            showBahan(rakBahan);
            cout << "Pilih nomor bahan untuk ditaruh ke pizza: ";
            int idxBahan;
            cin >> idxBahan;
            string namaBahan = getNamaBahanByIndex(rakBahan, idxBahan);

            if (namaBahan != "") {
                tambahToppingKePizza(mejaPizza, namaBahan);
                pushUndo(riwayatUndo, namaBahan);
                cout << "-> " << namaBahan << " berhasil ditambahkan ke atas pizza!" << endl;
            } else {
                cout << "-> Bahan tidak valid!" << endl;
            }
        } else if (aksi == 3) {
            if (!isStackUndoEmpty(riwayatUndo)) {
                string bahanUndo;
                popUndo(riwayatUndo, bahanUndo);
                hapusToppingTerakhir(mejaPizza);
                cout << "-> UNDO: " << bahanUndo << " berhasil dihapus dari pizza!" << endl;
            } else {
                cout << "-> Tidak ada gerakan topping yang bisa di-undo!" << endl;
            }
        } else if (aksi == 4) {
            tampilkanVisualPizza(mejaPizza);
        } else if (aksi == 5) {
            selesaiMasak = true;
        }
    }

    // 5. Tahap Oven dengan Loading Bar (Hanya Matang & Krispy)
    cout << "\n--- PROSES OVEN ---" << endl;
    cout << "1. Matang (Panggang standar - empuk & juicy)" << endl;
    cout << "2. Krispy (Panggang ekstra - garing & renyah)" << endl;
    cout << "Pilih tingkat kematangan oven (1 / 2): ";
    int waktuOven;
    cin >> waktuOven;

    if (waktuOven != 1 && waktuOven != 2) {
        waktuOven = 1;
    }

    animasiLoadingOven(waktuOven);

    if (waktuOven == 1) {
        mejaPizza.first->statusOven = "Matang";
    } else {
        mejaPizza.first->statusOven = "Krispy";
    }

    cout << "\n--- PROSES CUTTING ---" << endl;
    cout << "Mau dipotong menjadi berapa bagian? (4 / 6 / 8): ";
    cin >> mejaPizza.first->jumlahPotong;

    cout << "\n--- PROSES BOXING (STACK) ---" << endl;
    if (isStackEmpty(tumpukanBox)) {
        cout << "Box habis! Mengisi ulang 3 box ke Stack..." << endl;
        for (int i = 1; i <= 3; i++) pushBox(tumpukanBox, i);
    }
    int boxTerpakai;
    popBox(tumpukanBox, boxTerpakai);
    cout << "Mengambil Box #" << boxTerpakai << " dari tumpukan teratas (Pop)." << endl;

    tampilkanVisualPizza(mejaPizza);
    string alasanSalah;
    int pendapatan = hitungSkorPesanan(mejaPizza, pelangganSaatIni, alasanSalah);
    totalUang += pendapatan;

    int ratingCust;
    if (pendapatan == 100) ratingCust = 5;
    else if (pendapatan >= 70) ratingCust = 4;
    else if (pendapatan >= 50) ratingCust = 3;
    else if (pendapatan > 0) ratingCust = 2;
    else ratingCust = 1;

    cout << ">>> HASIL PENILAIAN " << pelangganSaatIni.namaPelanggan << " <<<" << endl;
    cout << "Rating Diberikan : " << ratingCust << "/5 Bintang (+$" << pendapatan << ")" << endl;
    if (alasanSalah == "") {
        cout << "Status           : Sempurna! Pesanan sesuai." << endl;
    } else {
        cout << "Alasan           : " << alasanSalah << "." << endl;
    }

    string detailRecap = pelangganSaatIni.targetMenu + " (" + pelangganSaatIni.targetKematangan + ")";
    insertRecap(recapHarian, pelangganSaatIni.namaPelanggan, detailRecap, ratingCust, pendapatan);
}

tampilkanRecapHarian(recapHarian, totalUang);

return 0;
}
