# Laporan Programming Assignment 1
## Kalkulator Umur dan Hari dalam Minggu

---

## Deskripsi Program

Program ini menerima input tanggal lahir dalam format `DD/MM/YYYY` dan menghasilkan tiga informasi: umur dalam tahun, umur dalam bulan, dan hari kelahiran.

---

## Implementasi Fungsi

### 1. `yearsOld` — Umur dalam Tahun

Menghitung selisih tahun antara tanggal lahir dan hari ini. Jika ulang tahun di tahun ini belum terlewati (bulan atau hari belum sampai), hasilnya dikurangi 1.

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

### 2. `monthsOld` — Umur dalam Bulan

Mengkonversi selisih tahun ke bulan lalu menambah selisih bulannya. Jika tanggal hari ini belum melewati tanggal lahir di bulan ini, hasilnya dikurangi 1.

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

### 3. `dayOfDate` — Hari dalam Seminggu

Menggunakan **Algoritma Tomohiko Sakamoto** — formula matematis yang menghitung hari dalam seminggu dari sebuah tanggal tanpa library tambahan. Januari dan Februari dianggap bagian dari tahun sebelumnya agar perhitungan tahun kabisat tetap akurat. Hasil modulo 7 menghasilkan indeks 0 (Minggu) sampai 6 (Sabtu).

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

## Contoh

**Input:** `01/01/1994`  
**Output:** `32 386 Sabtu`

Artinya, seseorang yang lahir 1 Januari 1994 berusia 32 tahun (386 bulan) per 30 Maret 2026, dan hari kelahirannya adalah Sabtu.

---

## Kesimpulan

Ketiga fungsi berhasil diimplementasikan dengan mempertimbangkan edge case seperti ulang tahun yang belum terlewati dan penanganan tahun kabisat pada perhitungan hari.
