#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS_LAYANAN = 10;

// Tingkat 1: tiga sub-masalah yang dipanggil main
void tampilkanAntrean(const string layanan[], const int tarif[], const int kuota[], const int terlayani[], int jumlah);
void layaniAntrean(const string layanan[], const int tarif[], int kuota[], int terlayani[], int jumlah);
void cetakRekapLoket(const string layanan[], const int tarif[], const int terlayani[], int jumlah);

// Tingkat 2: pembantu yang dipakai oleh tingkat 1 (bacaBulat juga dipakai main)
int bacaBulat(string label, int bawah, int atas);
int cetakBuktiAntrean(const string layanan[], const int tarif[], const int proses[], int jumlah);
int indeksTeramai(const int terlayani[], int jumlah);

int main() {
    string layanan[MAKS_LAYANAN] = {"Loket Umum", "Loket Pajak", "Loket BPJS", "Loket SIM", "Loket Paspor"};
    int tarif[MAKS_LAYANAN] = {15000, 12000, 5000, 6000, 8000};
    int kuota[MAKS_LAYANAN] = {10, 8, 20, 15, 12};
    int terlayani[MAKS_LAYANAN] = {};
    int jumlah_layanan = 5;

    int pilihan = 0;
    do {
        cout << "\n=== Sistem Antrean Loket ===\n";
        cout << "1. Lihat antrean & kuota\n";
        cout << "2. Panggil & layani antrean\n";
        cout << "3. Rekap layanan loket\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 3);

        switch (pilihan) {
            case 1:
                tampilkanAntrean(layanan, tarif, kuota, terlayani, jumlah_layanan);
                break;
            case 2:
                layaniAntrean(layanan, tarif, kuota, terlayani, jumlah_layanan);
                break;
            case 3:
                cetakRekapLoket(layanan, tarif, terlayani, jumlah_layanan);
                break;
            default:
                cout << "Loket ditutup. Terima kasih.\n";
        }
    } while (pilihan != 0);

    return 0;
}

// Mencetak daftar layanan loket bernomor beserta tarif dan sisa kuota antrean.
void tampilkanAntrean(const string layanan[], const int tarif[], const int kuota[], const int terlayani[], int jumlah) {
    cout << "\nNo  Layanan          Tarif  Kuota\n";
    for (int i = 0; i < jumlah; i++) {
        cout << setw(2) << i + 1 << "  "
             << left << setw(16) << layanan[i]
             << right << setw(7) << tarif[i]
             << setw(6) << kuota[i] << "\n";
    }
}

// Melayani satu sesi panggilan antrean: pilih loket berulang sampai 0, cetak bukti, lalu perbarui kuota.
void layaniAntrean(const string layanan[], const int tarif[], int kuota[], int terlayani[], int jumlah) {
    int proses[MAKS_LAYANAN] = {};
    tampilkanAntrean(layanan, tarif, kuota, terlayani, jumlah);

    int nomor = bacaBulat("Nomor loket (0 selesai)", 0, jumlah);
    while (nomor != 0) {
        int i = nomor - 1;
        int sisa = kuota[i] - proses[i];
        if (sisa == 0) {
            cout << "Kuota antrean " << layanan[i] << " habis.\n";
        } else {
            cout << "Sisa kuota " << layanan[i] << ": " << sisa << "\n";
            int banyak = bacaBulat("Jumlah nomor antrean", 1, sisa);
            proses[i] += banyak;
        }
        nomor = bacaBulat("Nomor loket (0 selesai)", 0, jumlah);
    }

    int total = cetakBuktiAntrean(layanan, tarif, proses, jumlah);
    if (total > 0) {
        for (int i = 0; i < jumlah; i++) {
            kuota[i] -= proses[i];
            terlayani[i] += proses[i];
        }
    }
}

// Mencetak rekap seluruh antrean terlayani, total biaya, dan loket teramai.
void cetakRekapLoket(const string layanan[], const int tarif[], const int terlayani[], int jumlah) {
    int total = 0;
    int total_antrean = 0;
    cout << "\n--- Rekap Loket ---\n";
    for (int i = 0; i < jumlah; i++) {
        if (terlayani[i] > 0) {
            cout << left << setw(16) << layanan[i] << right << setw(4) << terlayani[i]
                 << " x " << setw(6) << tarif[i] << " = " << setw(7) << terlayani[i] * tarif[i] << "\n";
            total += terlayani[i] * tarif[i];
            total_antrean += terlayani[i];
        }
    }
    cout << "Total pemasukan  : " << total << "\n";
    if (total_antrean > 0) {
        int t = indeksTeramai(terlayani, jumlah);
        cout << "Loket teramai    : " << layanan[t] << " (" << terlayani[t] << " antrean)\n";
    } else {
        cout << "Belum ada antrean dilayani.\n";
    }
}

// Pembacaan aman bilangan bulat dalam rentang bawah..atas.
int bacaBulat(string label, int bawah, int atas) {
    int n = 0;
    cout << label << ": ";
    cin >> n;
    while (cin.fail() || n < bawah || n > atas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". " << label << ": ";
        cin >> n;
    }
    return n;
}

// Mencetak rincian antrean yang diproses dan mengembalikan total biayanya.
int cetakBuktiAntrean(const string layanan[], const int tarif[], const int proses[], int jumlah) {
    int total = 0;
    cout << "\n--- Bukti Antrean ---\n";
    for (int i = 0; i < jumlah; i++) {
        if (proses[i] > 0) {
            cout << left << setw(16) << layanan[i] << right << setw(3) << proses[i]
                 << " x " << setw(6) << tarif[i] << " = " << setw(7) << proses[i] * tarif[i] << "\n";
            total += proses[i] * tarif[i];
        }
    }
    if (total == 0) {
        cout << "Tidak ada antrean diproses.\n";
    } else {
        cout << "Total            : " << total << "\n";
    }
    return total;
}

// Mengembalikan indeks loket dengan jumlah antrean terlayani terbanyak.
int indeksTeramai(const int terlayani[], int jumlah) {
    int teramai = 0;
    for (int i = 1; i < jumlah; i++) {
        if (terlayani[i] > teramai ? terlayani[i] > terlayani[teramai] : false) {
            teramai = i;
        }
    }
    return teramai;
}