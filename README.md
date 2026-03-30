# Tugas-Kedua
# Laporan Programming Assignment 1
## Kalkulator Umur dan Hari dalam Minggu

---

## Deskripsi Program

Program ini dibuat untuk menghitung umur seseorang berdasarkan tanggal lahir yang dimasukkan. Pengguna cukup memasukkan tanggal lahir dalam format `DD/MM/YYYY`, dan program akan memberikan tiga informasi sekaligus — berapa tahun usianya, berapa total bulannya, dan hari apa ia dilahirkan.

---

## Fungsi yang Diimplementasikan

### 1. `yearsOld` — Menghitung Umur dalam Tahun

Cara paling sederhana menghitung umur adalah dengan mengurangi tahun lahir dari tahun sekarang. Tapi ada satu hal yang sering terlewat: bagaimana kalau ulang tahunnya belum tiba di tahun ini?

Karena itu, setelah menghitung selisih tahun, program mengecek dua kondisi tambahan:
- Kalau bulan sekarang masih sebelum bulan lahir, berarti belum ulang tahun — jadi umurnya dikurangi 1.
- Kalau bulannya sama tapi harinya belum sampai, kondisinya sama — dikurangi 1 juga.

Dengan begitu, hasil yang didapat selalu mencerminkan umur yang sebenarnya, bukan sekadar selisih tahun mentah.

```cpp
int yearsOld(tm* inputTgl, tm* currentTgl)
{
    int years = (currentTgl->tm_year) - (inputTgl->tm_year);

    if (currentTgl->tm_mon < inputTgl->tm_mon ||
       (currentTgl->tm_mon == inputTgl->tm_mon && currentTgl->tm_mday < inputTgl->tm_mday))
    {
        years--;
    }

    return years;
}
```

---

### 2. `monthsOld` — Menghitung Umur dalam Bulan

Fungsi ini bekerja mirip dengan `yearsOld`, tapi hasilnya dalam satuan bulan secara keseluruhan — bukan bulan sisa setelah tahun dikurangi.

Caranya: selisih tahun dikonversi dulu ke bulan (dikalikan 12), lalu ditambah selisih bulannya langsung. Setelah itu, ada pengecekan serupa — kalau hari ini masih lebih awal dari tanggal lahir di bulan yang sama, berarti bulan ini belum genap, jadi hasilnya dikurangi 1.

```cpp
int monthsOld(tm* inputTgl, tm* currentTgl)
{
    int months = (currentTgl->tm_year - inputTgl->tm_year) * 12
               + (currentTgl->tm_mon  - inputTgl->tm_mon);

    if (currentTgl->tm_mday < inputTgl->tm_mday)
    {
        months--;
    }

    return months;
}
```

---

### 3. `dayOfDate` — Menentukan Hari dalam Seminggu

Untuk mengetahui hari dari sebuah tanggal tanpa membuka kalender, program menggunakan **Algoritma Tomohiko Sakamoto** — sebuah formula matematis yang cukup ringkas namun akurat untuk semua tanggal dalam kalender Gregorian.

Ide dasarnya adalah setiap bulan punya "offset" tersendiri terhadap pola hari dalam seminggu. Januari dan Februari diperlakukan sedikit berbeda: keduanya dianggap sebagai bagian dari tahun sebelumnya, karena tahun kabisat baru terasa dampaknya setelah Februari.

Setelah semua faktor (tahun, tahun kabisat, dan offset bulan) dijumlahkan dan dibagi 7, sisanya langsung menunjukkan hari — mulai dari 0 untuk Minggu hingga 6 untuk Sabtu.

```cpp
string dayOfDate(tm* inputTgl)
{
    string namaHari[] = {"Minggu", "Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu"};

    int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};

    int y = inputTgl->tm_year + 1900;
    int m = inputTgl->tm_mon  + 1;
    int d = inputTgl->tm_mday;

    if (m < 3) y--;

    int hari = (y + y/4 - y/100 + y/400 + t[m-1] + d) % 7;

    return namaHari[hari];
}
```

---

## Contoh Penggunaan

**Input:**
```
01/01/1994
```

**Output:**
```
32 386 Sabtu
```

Artinya, seseorang yang lahir pada 1 Januari 1994 sudah berusia 32 tahun atau setara 386 bulan per 30 Maret 2026. Dan ternyata, hari kelahirannya jatuh pada hari Sabtu.

---

## Kesimpulan

Ketiga fungsi berhasil diimplementasikan dan menghasilkan output yang sesuai. Fungsi `yearsOld` dan `monthsOld` sama-sama mempertimbangkan apakah ulang tahun sudah terlewati atau belum, sehingga hasilnya tidak sekadar selisih angka mentah. Sementara `dayOfDate` memanfaatkan Algoritma Tomohiko Sakamoto yang terbukti akurat tanpa perlu library kalender tambahan.
