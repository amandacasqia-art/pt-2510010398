# P09 Fungsi dan Pemrograman Modular

Folder kode Pertemuan 9 Pemrograman Terstruktur, pertemuan pertama setelah UTS. Flowchart mulai memakai
simbol kelima: proses terdefinisi (persegi bergaris ganda) untuk pemanggilan fungsi; isi fungsinya digambar
sebagai flowchart tersendiri yang diawali "Mulai namaFungsi" dan diakhiri "Kembali".

## Isi

| Berkas | Kegunaan |
|---|---|
| `fungsi_dasar.cpp` | Prototipe, definisi, parameter, return; fungsi `void`; memanggil fungsi tiga kali |
| `nilai_vs_referensi.cpp` | Pass by value (salinan) vs pass by reference (`&`); `tukar(a, b)` |
| `lingkup.cpp` | Variabel lokal lahir dan mati bersama fungsinya; variabel global diubah diam-diam dari dua fungsi |
| `baca_aman.cpp` | Pelunasan utang P7: empat salinan pembacaan aman menjadi satu fungsi `bacaKomponen(label)` dan `bacaNama()` |
| `sinilai_v07_awal.cpp` | Starter SiNilai v0.7: main dan prototipe sudah jadi, tiga fungsi terisi, enam fungsi TODO diisi dari v0.6 milikmu |
| `contoh_masukan.txt` | Sama dengan Pertemuan 7 (sengaja berantakan); keluaran v0.7 harus persis sama dengan v0.6 |
| `.vscode/`, `.gitignore` | Sama dengan pertemuan sebelumnya |

## Fungsi-fungsi SiNilai v0.7

| Fungsi | Parameter | Mengembalikan | Status di starter |
|---|---|---|---|
| `bacaJumlah()` | tidak ada | `int` jumlah mahasiswa yang sah | sudah diisi (contoh) |
| `bacaNama()` | tidak ada | `string` nama yang sah dan rapi | TODO 2 |
| `bacaKomponen(string label)` | label (by value) | `double` 0 sampai 100 | TODO 1 |
| `bacaData(string& nama, string& npm, double& ...)` | enam referensi | `void`; mengisi variabel main | TODO 3 |
| `hitungNilaiAkhir(double, double, double, double)` | empat komponen | `double` nilai akhir | sudah diisi (contoh) |
| `hurufMutu(double nilai_akhir)` | nilai akhir | `string` huruf | TODO 4 |
| `cetakBaris(string, double, string, bool)` | data satu mahasiswa | `void` | sudah diisi (contoh) |
| `perbaruiPenghitung(char awal, int& a, ..., int& e)` | huruf pertama dan lima referensi | `void`; menambah penghitung main | TODO 5 |
| `cetakSebaran(int a, ..., int e)` | lima penghitung (by value) | `void` | TODO 6 |

Bobot komponen ditulis sebagai konstanta global (`const`), bukan variabel global: konstanta tidak pernah
berubah sehingga aman dibaca dari fungsi mana pun.

## Yang dikumpulkan mahasiswa

Folder `p09` di repository `pt-NPM` berisi `sinilai_v07.cpp`. Lihat Modul Pertemuan 9 bagian E.

## Deklarasi AI

AI yang digunakan dalam pengerjaan ini adalah : GPT.
Prompt: Apakah program yang dihasilkan sudah berjalan dengan baik dan sesuai dengan instruksi serta ketentuan soal?
Umpan Balik AI: Program berhasil dibuat dan dijalankan tanpa kendala. File contoh dapat dibaca dengan baik, dan laporan kelas berhasil ditampilkan. Selanjutnya, perlu dilakukan pengecekan kembali pada format data yang tidak diterima agar seluruh data mahasiswa dapat terbaca dan ditampilkan secara tepat.
AI yang digunakan dalam pengerjaan ini adalah : Gemini.
Prompt:apakah codingan diatas sudah benar, dan tidak ada kekurangan?
Umpan Balik AI: Codingan SiNilai v0.7 secara keseluruhan sudah memiliki struktur yang baik dan sebagian besar fungsi sudah benar. Namun, masih ada beberapa bagian yang perlu diperbaiki, yaitu fungsi bacaNama() yang belum memiliki validasi dan perapian huruf kapital di awal kata, fungsi hurufMutu() yang perlu disesuaikan dengan ketentuan nilai v0.6, fungsi perbaruiPenghitung() yang perlu mengikuti penggunaan default e++, serta fungsi cetakSebaran() yang judulnya harus disesuaikan dengan instruksi. Selain itu, fungsi cetakBaris() sudah memiliki prototipe tetapi belum memiliki isi sehingga dapat menyebabkan error saat program dijalankan. Jadi, codingan ini belum sepenuhnya benar dan masih perlu dilengkapi agar seluruh fungsi berjalan dengan baik serta hasilnya sama persis dengan SiNilai v0.6.

AI yang digunakan dalam pengerjaan ini adalah : Gemini.
Prompt:apakah codingan diatas sudah benar, dan tidak ada kekurangan?
Umpan Balik AI: Codingan SiNilai v0.7 secara keseluruhan sudah memiliki struktur yang baik dan sebagian besar fungsi sudah benar. Namun, masih ada beberapa bagian yang perlu diperbaiki, yaitu fungsi bacaNama() yang belum memiliki validasi dan perapian huruf kapital di awal kata, fungsi hurufMutu() yang perlu disesuaikan dengan ketentuan nilai v0.6, fungsi perbaruiPenghitung() yang perlu mengikuti penggunaan default e++, serta fungsi cetakSebaran() yang judulnya harus disesuaikan dengan instruksi. Selain itu, fungsi cetakBaris() sudah memiliki prototipe tetapi belum memiliki isi sehingga dapat menyebabkan error saat program dijalankan. Jadi, codingan ini belum sepenuhnya benar dan masih perlu dilengkapi agar seluruh fungsi berjalan dengan baik serta hasilnya sama persis dengan SiNilai v0.6.
