#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

// Membaca nilai angka dari satu baris
double bacaNilai(string prompt) {
    double nilai = 0;
    bool sah = false;

    do {
        cout << prompt;
        string baris, lebihan;
        getline(cin, baris);
        istringstream pembaca(baris);

        sah = static_cast<bool>(pembaca >> nilai);
        if (sah && (pembaca >> lebihan)) sah = false;
        if (sah && (nilai < 0 || nilai > 100)) sah = false;

        if (!sah) cout << "Harus angka 0 sampai 100. ";
    } while (!sah);

    return nilai;
}

// Memeriksa nama mahasiswa
bool validasiNama(string nama) {
    int banyakHuruf = 0;

    for (size_t i = 0; i < nama.size(); i++) {
        if (nama[i] == ' ') continue;

        if (!isalpha(static_cast<unsigned char>(nama[i]))) {
            cout << "Nama tidak boleh mengandung angka.\n";
            return false;
        }
        banyakHuruf++;
    }

    if (banyakHuruf == 0) {
        cout << "Nama tidak boleh kosong.\n";
    }
    return banyakHuruf > 0;
}

// Mengubah nama menjadi huruf kapital di awal kata
void rapikanNama(string &nama) {
    char sebelumnya = ' ';

    for (char &huruf : nama) {
        unsigned char c = huruf;
        huruf = (sebelumnya == ' ') ? toupper(c) : tolower(c);
        sebelumnya = huruf;
    }
}

int main() {
    const double BOBOT_KEHADIRAN = 0.10;
    const double BOBOT_MINGGUAN = 0.45;
    const double BOBOT_UTS = 0.25;
    const double BOBOT_UAS = 0.20;

    int jumlah_mahasiswa = 0;

    cout << "=== SiNilai v0.6 ===\n";
    cout << "Jumlah mahasiswa (paling sedikit 1): ";

    bool jumlahSah = false;
    while (!jumlahSah) {
        string baris, lebihan;
        getline(cin, baris);
        istringstream pembaca(baris);

        if (pembaca >> jumlah_mahasiswa && jumlah_mahasiswa > 0) {
            jumlahSah = !(pembaca >> lebihan);
        }

        if (!jumlahSah) {
            cout << "Jumlah mahasiswa tidak valid. Masukkan lagi "
                 << "(paling sedikit 1): ";
        }
    }

    cout.setf(ios::fixed, ios::floatfield);
    cout.precision(2);

    double total_nilai = 0, nilai_tertinggi = -1;
    string nama_tertinggi;

    int jumlah_lulus = 0;
    int jumlah_a = 0, jumlah_b = 0, jumlah_c = 0, jumlah_d = 0, jumlah_e = 0;

    int nomor = 1;
    while (nomor <= jumlah_mahasiswa) {
        cout << "\n--- Mahasiswa ke-" << nomor
             << " dari " << jumlah_mahasiswa << " ---\n";

        // Input dan validasi nama
        string nama;
        do {
            cout << "Nama      : ";
            getline(cin, nama);
        } while (!validasiNama(nama));

        rapikanNama(nama);

        // Input NPM
        string npm;
        cout << "NPM       : ";
        getline(cin, npm);

        // Input nilai dengan validasi
        double kehadiran = bacaNilai("Kehadiran : ");
        double mingguan = bacaNilai("Mingguan  : ");
        double uts = bacaNilai("UTS       : ");
        double uas = bacaNilai("UAS       : ");

        // Menghitung nilai akhir
        double nilai_akhir = kehadiran * BOBOT_KEHADIRAN;
        nilai_akhir += mingguan * BOBOT_MINGGUAN;
        nilai_akhir += uts * BOBOT_UTS;
        nilai_akhir += uas * BOBOT_UAS;

        // Menentukan huruf mutu
        string huruf_mutu;

        if (nilai_akhir < 40) huruf_mutu = "E";
        else if (nilai_akhir < 60) huruf_mutu = "D";
        else if (nilai_akhir < 65) huruf_mutu = "C";
        else if (nilai_akhir < 70) huruf_mutu = "C+";
        else if (nilai_akhir < 75) huruf_mutu = "B";
        else if (nilai_akhir < 80) huruf_mutu = "B+";
        else huruf_mutu = "A";

        bool lulus = !(nilai_akhir < 60);

        // Menampilkan hasil mahasiswa
        cout << "  " << setw(20) << left << nama;
        cout << setw(7) << right << nilai_akhir << "  ";
        cout << setw(3) << left << huruf_mutu;
        cout << (lulus ? "Lulus" : "Belum lulus") << "\n";

        // Menghitung laporan kelas
        total_nilai += nilai_akhir;
        jumlah_lulus += lulus ? 1 : 0;

        char kelompok = huruf_mutu.at(0);
        if (kelompok == 'A') ++jumlah_a;
        else if (kelompok == 'B') ++jumlah_b;
        else if (kelompok == 'C') ++jumlah_c;
        else if (kelompok == 'D') ++jumlah_d;
        else ++jumlah_e;

        if (nilai_tertinggi < nilai_akhir) {
            nama_tertinggi = nama;
            nilai_tertinggi = nilai_akhir;
        }

        nomor++;
    }

    // Laporan kelas
    int belum_lulus = jumlah_mahasiswa - jumlah_lulus;
    double rata_rata = total_nilai / jumlah_mahasiswa;

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : " << belum_lulus << "\n";
    cout << "Rata-rata kelas  : " << rata_rata << "\n";
    cout << "Tertinggi        : " << nama_tertinggi;
    cout << " (" << nilai_tertinggi << ")\n";

    // Sebaran huruf mutu
    cout << "\nSebaran huruf mutu:\n";

    for (char huruf = 'A'; huruf <= 'E'; huruf++) {
        int banyak;

        switch (huruf) {
            case 'A': banyak = jumlah_a; break;
            case 'B': banyak = jumlah_b; break;
            case 'C': banyak = jumlah_c; break;
            case 'D': banyak = jumlah_d; break;
            default:  banyak = jumlah_e;
        }

        // string(banyak, '#') membuat # sebanyak banyak
        cout << huruf << " | " << string(banyak, '#') << " " << banyak << "\n";
    }

    return 0;
}
