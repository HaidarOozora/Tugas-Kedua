#include <iostream>
#include <string>
#include <ctime>
#include <sstream>
#include <string>

using namespace std;

int yearsOld(tm* inputTgl, tm* currentTgl);
int monthsOld(tm* inputTgl, tm* currentTgl);
string dayOfDate(tm* inputTgl);

int main(int argc, char ** argv) 
{
    time_t currentTime;
    time(&currentTime);
    tm* currentTgl = localtime(&currentTime);

    int yearinput, monthinput, dayinput;
    string inputstr;
    char ch;
    cin >> inputstr;
    stringstream ss(inputstr);
    ss >> dayinput >> ch >> monthinput >> ch >> yearinput;
    
    tm* inputTgl = new tm();
    inputTgl->tm_year = yearinput-1900;
    inputTgl->tm_mon = monthinput-1;
    inputTgl->tm_mday = dayinput;

    int ageOfYear = yearsOld(inputTgl, currentTgl);
    int ageOfMonth = monthsOld(inputTgl, currentTgl);
    string dayName = dayOfDate(inputTgl);

    cout << ageOfYear << " " << ageOfMonth << " " << dayName;

    return 0;
}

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