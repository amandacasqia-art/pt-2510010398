# Rancangan Top-Down: Layanan Antrean Loket Terpadu

Dokumen ini disusun sebelum penulisan kode C++ dimulai, sebagai acuan perancangan top-down dan penyempurnaan bertahap pada Pertemuan 11.

## 1. Masalah dan pengguna

Sebuah unit layanan loket menangani pemanggilan antrean secara berurutan sesuai jenis loket yang dipilih pemohon. Dalam satu sesi layanan, pemohon dapat memilih loket tertentu dan menentukan banyaknya nomor antrean yang diproses, lalu sistem menghitung total biaya administrasi sekaligus mencetak rincian bukti antrean. Setiap antrean yang selesai diproses akan mengurangi sisa kuota loket tersebut dan menambah jumlah antrean terlayani. Ketika jam layanan berakhir, petugas memerlukan ringkasan pemasukan keseluruhan serta informasi loket mana yang paling banyak melayani antrean. Aplikasi ini digunakan oleh satu orang petugas loket di satu komputer melalui tampilan terminal.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu jenis loket)

| Larik                     | Tipe     | Isi                                                         | Berubah selama program?                   |
|---------------------------|----------|-------------------------------------------------------------|-------------------------------------------|
| `layanan[MAKS_LAYANAN]`   | `string` | sebutan jenis loket layanan                                 | tidak                                     |
| `tarif[MAKS_LAYANAN]`     | `int`    | biaya administrasi per nomor antrean (rupiah)               | tidak                                     |
| `kuota[MAKS_LAYANAN]`     | `int`    | sisa kuota nomor antrean yang masih tersedia                | ya, berkurang saat nomor antrean diproses |
| `terlayani[MAKS_LAYANAN]` | `int`    | total antrean yang telah rampung dilayani                   | ya, bertambah saat nomor antrean diproses |
| `jumlah_layanan`          | `int`    | banyaknya loket yang aktif dipakai (5 dari daya tampung 10) | tidak                                     |

## 3. Bagan hierarki

main
|- bacaBulat              (tingkat 2, dipanggil juga oleh layaniAntrean)
|- tampilkanAntrean       (tingkat 1, dipanggil juga oleh layaniAntrean)
|- layaniAntrean          (tingkat 1                                   )
|    |- tampilkanAntrean
|    |- bacaBulat
|    |- cetakBuktiAntrean (tingkat 2                                   )
|- cetakRekapLoket        (tingkat 1                                   )
|- indeksTeramai          (tingkat 2                                   )

## 4. Tabel fungsi

| Fungsi                                                       | Tugas (satu kalimat)                                                                                           | Parameter                                      | Mengembalikan  | Tahap |
|--------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------|------------------------------------------------|----------------|-------|
| `main`                                                       | Mengatur perulangan menu utama untuk melihat kuota, melayani antrean, membuka rekap, atau keluar               | -                                              | `0`            | 1     |
| `bacaBulat(label, bawah, atas)`                              | Membaca input bilangan bulat dalam rentang yang ditentukan sampai nilainya sah                                 | label, batas bawah, batas atas                 | `int` yang sah | 2     |
| `tampilkanAntrean(layanan, tarif, kuota, terlayani, jumlah)` | Mencetak daftar loket bernomor beserta tarif dan sisa kuota yang ada                                           | seluruh larik dan jumlah bersifat `const`      | `void`         | 2     |
| `layaniAntrean(layanan, tarif, kuota, terlayani, jumlah)`    | Menjalankan satu sesi pemrosesan antrean berulang, mencetak bukti, lalu memperbarui kuota dan jumlah terlayani | `kuota` dan `terlayani` diubah (tanpa `const`) | `void`         | 3     |
| `cetakBuktiAntrean(layanan, tarif, proses, jumlah)`          | Menampilkan rincian nomor antrean yang diproses serta mengembalikan total biayanya                             | tiga larik `const` dan jumlah                  | `int` total    | 3     |
| `cetakRekapLoket(layanan, tarif, terlayani, jumlah)`         | Menyajikan rekap antrean tiap loket, total pemasukan, dan loket dengan jumlah pelayanan tertinggi              | tiga larik `const` dan jumlah                  | `void`         | 2     |
| `indeksTeramai(terlayani, jumlah)`                           | Mencari indeks loket yang memiliki catatan antrean terlayani paling banyak                                     | larik `const` dan jumlah                       | `int` indeks   | 2     |

## 5. Rencana tahap

1. Tahap 1 (kerangka): Menyusun `main` lengkap dengan menu serta membuat stub untuk seluruh fungsi; program dikompilasi dan navigasi antar-menu diuji sejak awal.
2. Tahap 2: Merinci `bacaBulat`, `tampilkanAntrean`, `cetakRekapLoket`, dan `indeksTeramai` sehingga pengecekan batas input, tampilan kuota, serta rekap akhir sudah berfungsi.
3. Tahap 3: Merinci `layaniAntrean` dan `cetakBuktiAntrean` untuk melengkapi pemrosesan antrean, lalu menguji keseluruhan alur menggunakan `contoh_masukan.txt`.

## 6. Uji yang direncanakan

- Memproses `2` antrean pada loket 1 (tarif `15000`) dan `5` antrean pada loket 3 (tarif `5000`): bukti menampilkan total `55000` dan sisa kuota loket 1 berkurang menjadi `8`.
- Memasukkan angka `20` saat sisa kuota loket 1 tinggal `8` lalu memasukkan `8`, kemudian memilih kembali loket 1 saat kuotanya sudah habis: angka `20` ditolak karena melewati batas, dan pilihan berikutnya menampilkan pemberitahuan bahwa kuota antrean sudah habis.
- Mengetikkan huruf `abc` ketika diminta nomor loket: ditolak oleh `bacaBulat` dan meminta input ulang secara aman tanpa perulangan tak berujung.
- Membuka menu rekap loket setelah seluruh sesi selesai: loket 1 tercatat `10` antrean, loket 3 tercatat `5` antrean, total pemasukan `175000`, dan loket teramai adalah loket 1 (`10 antrean`).