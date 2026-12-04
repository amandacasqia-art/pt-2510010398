// UTS Praktikum Paket B: Fotokopi Kampus.
// Lengkapi TODO 1 sampai TODO 6 sesuai lembar soal. Bagian yang sudah ada jangan diubah kecuali diminta.
// Bangun dengan baseline kelas; program harus bebas warning. Uji dengan: ./fotokopi < contoh_masukan.txt
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;

int main() {
    const int HARGA_KECIL = 300;     // 1 sampai 50 halaman
    const int HARGA_SEDANG = 250;    // 51 sampai 200 halaman
    const int HARGA_BESAR = 200;     // lebih dari 200 halaman
int main(){
    const int HARGA_KECIL = 300;  // 1 sampai 50 halaman
    const int HARGA_SEDANG = 250; // 51 sampai 200 halaman
    const int HARGA_BESAR = 200;  // lebih dari 200 halaman
    const int BATAS_KECIL = 50;
    const int BATAS_SEDANG = 200;
    const int MAKS_HALAMAN = 1000;

    int jumlah = 0;
    cout << "=== Fotokopi Kampus ===\n";
    cout << "Jumlah pesanan: ";
    cin >> jumlah;

    while (cin.fail() || jumlah < 1) {           // contoh pembacaan aman; pakai pola ini untuk halaman
    while (cin.fail() || jumlah < 1)
    { // contoh pembacaan aman; pakai pola ini untuk halaman
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat paling sedikit 1. Jumlah pesanan: ";
        cin >> jumlah;
    }
    cin.ignore(1000, '\n');

    cout << fixed << setprecision(2);

    int total_halaman = 0;
    int total_pendapatan = 0;
    int banyak_kecil = 0;
    int banyak_sedang = 0;
    int banyak_besar = 0;
    // TODO 5a: deklarasikan penampung biaya terbesar (mulai -1) dan nama pemesannya.
    int biaya_terbesar = 0;
    string nama_terbesar;

    for (int i = 1; i <= jumlah; i++) {
    int biaya_terbesar = -1;
    string nama_terbesar = "";

    for (int i = 1; i <= jumlah; i++)
    {
        string nama;
        int halaman = 0;
        char warna = ' ';

        cout << "\n--- Pesanan ke-" << i << " dari " << jumlah << " ---\n";

        // TODO 1: baca nama dengan getline sampai sah (tidak kosong atau hanya spasi, dan tanpa angka),
        //         lalu rapikan menjadi Huruf Besar Di Awal Kata.
        //         Pesan penolakan: "Nama tidak boleh kosong." dan "Nama tidak boleh mengandung angka."
        bool nama_valid = false;

        while (!nama_valid) {
            cout << "Nama pemesan : ";
            getline(cin,nama);

            bool kosong = true;
            bool ada_angka = false;

            for (char c : nama){
                if (isspace(static_cast<unsigned char>(c))){
                    kosong = false;
                }

                if (isdigit(static_cast<unsigned char>(c))) {
                    ada_angka = true;
                }
            }

            if (kosong) {
                cout << "Nama tidak boleh kosong.\n";
            } else if (ada_angka) {
                cout << "Nama tidak boleh mengandung angka.\n";
            } else {
                nama_valid = true;
            }
        }

        bool awal_kata = true;
        for (char &c : nama) {
            if(isspace(static_cast<unsigned char>(c))) {
                awal_kata = true;   
            } else {
                if (awal_kata){
                    c= static_cast<char>(
                        toupper(static_cast<unsigned char>(c)));
                    awal_kata = false;
                }else{
                    c= static_cast<char>(
                        tolower(static_cast<unsigned char>(c)));

                }
        bool nama_valid;

        do
        {
            cout << "Nama pemesan : ";
            getline(cin, nama);

            nama_valid = true;
            bool ada_huruf = false;

            for (char c : nama)
            {
                unsigned char karakter = static_cast<unsigned char>(c);

                if (isdigit(karakter))
                {
                    nama_valid = false;
                    cout << "Nama tidak boleh mengandung angka.\n";
                    break;
                }

                if (!isspace(karakter))
                {
                    ada_huruf = true;
                }
            }

            if (nama_valid && !ada_huruf)
            {
                nama_valid = false;
                cout << "Nama tidak boleh kosong.\n";
            }

        } while (!nama_valid);

        // Merapikan nama menjadi Huruf Besar Di Awal Kata
        bool huruf_awal = true;

        for (char &c : nama)
        {
            unsigned char karakter = static_cast<unsigned char>(c);

            if (isspace(karakter))
            {
                huruf_awal = true;
            }
            else
            {
                c = static_cast<char>(
                    huruf_awal ? toupper(karakter) : tolower(karakter));
                huruf_awal = false;
            }
        }

        // TODO 2: baca halaman dengan aman (bilangan bulat 1 sampai MAKS_HALAMAN), pola seperti jumlah di atas.
        //         Pesan penolakan: "Harus bilangan bulat 1 sampai 1000. Halaman: "
        cout << "Halaman (1-" << MAKS_HALAMAN << "): ";
        cin >> halaman;

        while (cin.fail() || halaman < 1 ||
            halaman > MAKS_HALAMAN) {
            cin.clear();
            cin.ignore(1000,'\n');
            cout << "Harus bilangan bulat 1 sampai 1000. Halaman: ";
            cin >> halaman;
        }
        // TODO 3: baca warna (char), jadikan huruf besar, ulangi selama bukan 'Y' atau 'T'.
        //         Pesan penolakan: "Hanya Y atau T. Berwarna (Y/T): "
        cout << "Berwarna (Y/T): ";
        cin >> warna;

        warna = static_cast<char>(
            toupper(static_cast<unsigned char>(warna)));

        while (warna != 'Y' && warna != 'T'){
            cout << "Hanya Y atau T. Berwarna (Y/T):";
            cin >> warna;

            warna = static_cast<char>(
                toupper(static_cast<unsigned char>(warna)));
        }
        cin.ignore(1000, '\n');

        // TODO 4: tentukan harga per halaman dari jumlah halaman (kecil, sedang, besar) dan tambah
        //         penghitung kategorinya; biaya = halaman * harga, dikali 2 bila berwarna.
        int harga_per_halaman = 0;

        if (halaman <=BATAS_KECIL){
            harga_per_halaman = HARGA_KECIL;
            banyak_kecil++;
        }else if (halaman <= BATAS_SEDANG){
             harga_per_halaman = HARGA_SEDANG;
             banyak_sedang++;
        }else{
            harga_per_halaman = HARGA_BESAR;
            banyak_besar++;

        string input_halaman;
        bool halaman_valid = false;

        do
        {
            getline(cin, input_halaman);

            try
            {
                size_t posisi;
                int nilai = stoi(input_halaman, &posisi);

                if (posisi == input_halaman.length() &&
                    nilai >= 1 && nilai <= MAKS_HALAMAN)
                {
                    halaman = nilai;
                    halaman_valid = true;
                }
            }
            catch (...)
            {
                halaman_valid = false;
            }

            if (!halaman_valid)
            {
                cout << "Harus bilangan bulat 1 sampai 1000. Halaman: ";
            }

        } while (!halaman_valid);
        // TODO 3: baca warna (char), jadikan huruf besar, ulangi selama bukan 'Y' atau 'T'.
        //         Pesan penolakan: "Hanya Y atau T. Berwarna (Y/T): "
        string input_warna;
        bool warna_valid = false;

        do
        {
            cout << "Berwarna (Y/T): ";
            getline(cin, input_warna);

            if (input_warna.length() == 1)
            {
                warna = static_cast<char>(
                    toupper(static_cast<unsigned char>(input_warna[0])));

                warna_valid = (warna == 'Y' || warna == 'T');
            }

            if (!warna_valid)
            {
                cout << "Hanya Y atau T. Berwarna (Y/T): ";
            }

        } while (!warna_valid);
        // TODO 4: tentukan harga per halaman dari jumlah halaman (kecil, sedang, besar) dan tambah
        //         penghitung kategorinya; biaya = halaman * harga, dikali 2 bila berwarna.
        int harga_per_halaman;

        switch (halaman <= BATAS_KECIL ? 1 : halaman <= BATAS_SEDANG ? 2
                                                                     : 3)
        {

        case 1:
            harga_per_halaman = HARGA_KECIL;
            banyak_kecil++;
            break;

        case 2:
            harga_per_halaman = HARGA_SEDANG;
            banyak_sedang++;
            break;

        default:
            harga_per_halaman = HARGA_BESAR;
            banyak_besar++;
            break;
        }

        int biaya = halaman * harga_per_halaman;

        if (warna == 'Y'){
            biaya *=2;
        }
        cout << "  " << left << setw(16) << nama << right << setw(6) << halaman;
            
        if (warna == 'Y') {
            cout << setw(7) << "Warna";
        } else {
            cout << setw(7) << "Hitam";
        }
        biaya = (warna == 'Y') ? biaya * 2 : biaya;

        // Mencetak data pesanan
        cout << "  " << left << setw(16) << nama
             << right << setw(6) << halaman;

        if (warna == 'Y')
        {
            cout << setw(7) << "Warna";
        }
        else
        {
            cout << setw(7) << "Hitam";
        }

        cout << setw(9) << biaya << "\n";

        total_halaman += halaman;
        total_pendapatan += biaya;
        // TODO 5b: perbarui biaya terbesar dan nama pemesannya bila biaya ini lebih besar.
            if (biaya > biaya_terbesar){
                biaya_terbesar = biaya;
                nama_terbesar = nama;
            }

        // TODO 5b: perbarui biaya terbesar dan nama pemesannya bila biaya ini lebih besar.
        if (biaya_terbesar < biaya)
        {
            nama_terbesar = nama;
            biaya_terbesar = biaya;
        }
    }

    cout << "\n=== Rekap Hari Ini ===\n";
    cout << "Jumlah pesanan    : " << jumlah << "\n";
    cout << "Total halaman     : " << total_halaman << "\n";
    cout << "Total pendapatan  : " << total_pendapatan << "\n";
    cout << "Rata-rata halaman : " << static_cast<double>(total_halaman) / jumlah << "\n";
    // TODO 5c: cetak "Terbesar          : " diikuti nama dan biaya terbesar dalam kurung.
    cout << "Terbesar       :"<<biaya_terbesar
        <<"("<< biaya_terbesar << ")\n";
    
    // TODO 6: tiga baris batang (Kecil, Sedang, Besar) memakai perulangan bersarang:
    //         perulangan luar memilih label dan jumlahnya, perulangan dalam mencetak tanda # sebanyak itu.
    //         Format tiap baris: label rata kiri selebar 7, lalu "| ", batang, spasi, jumlah. Contoh: "Kecil  | ## 2"
    cout << "\nSebaran ukuran pesanan:\n";

    string label[] = {"Kecil", "Sedang", "Besar"};
    int banyak[] = {banyak_kecil, banyak_sedang, banyak_besar};
     for (int i = 0; i < 3; i++){
        cout << left << setw(7) << label[i] << "| ";

        for (int j =0; j < banyak[i]; j++) {
            cout << "#";
        }

        cout << "" << banyak[i] << "\n";
     }

    cout << "Rata-rata halaman : "
         << static_cast<double>(total_halaman) / jumlah << "\n";

    // TODO 5c: cetak "Terbesar          : " diikuti nama dan biaya terbesar dalam kurung.
    cout << "Terbesar          : " << nama_terbesar
         << " (" << biaya_terbesar << ")\n";

    // TODO 6: tiga baris batang (Kecil, Sedang, Besar) memakai perulangan bersarang:
    //         perulangan luar memilih label dan jumlahnya, perulangan dalam mencetak tanda # sebanyak itu.
    //         Format tiap baris: label rata kiri selebar 7, lalu "| ", batang, spasi, jumlah. Contoh: "Kecil  | ## 2"
    string label[] = {"Kecil", "Sedang", "Besar"};
    int banyak[] = {banyak_kecil, banyak_sedang, banyak_besar};

    int jumlah_kategori = 3;

    for (int i = 0; i < jumlah_kategori; i++)
    {
        cout << left << setw(7) << label[i] << "| ";

        int jumlah_batang = banyak[i];

        for (int j = 1; j <= jumlah_batang; j++)
        {
            cout << "#";
        }

        cout << " " << jumlah_batang << '\n';
    }

    return 0;
}
