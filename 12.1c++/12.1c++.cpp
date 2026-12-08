// Lab_12_1.cpp
// Лабораторна робота № 12.1. Бінарні файли. Варіант 9
#include <iostream>
#include <fstream>

using namespace std;

void CreateBIN(const char* fname)           // створення файлу дійсних чисел
{
    ofstream fout(fname, ios::binary);      // відкрили файл для запису
    double x;                               // введене число
    char ch;                                // чи продовжувати введення

    do
    {
        cout << "enter number: "; cin >> x;
        fout.write((char*)&x, sizeof(x));   // записали число у файл
        cout << "continue? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    cout << endl;
}

void PrintBIN(const char* fname)            // виведення файлу на екран
{
    ifstream fin(fname, ios::binary);       // відкрили файл для зчитування
    double x;

    while (fin.read((char*)&x, sizeof(x)))  // поки можна прочитати число
        cout << x << endl;
    cout << endl;
}

// переписує з файлу fname у файл gname аргументи функції lg x (x > 0),
// повертає кількість переписаних чисел
int ProcessBIN(const char* fname, const char* gname)
{
    ifstream f(fname, ios::binary);
    ofstream g(gname, ios::binary);
    double x;
    int count = 0;

    while (f.read((char*)&x, sizeof(x)))
    {
        if (x > 0)                          // lg x визначений лише для x > 0
        {
            g.write((char*)&x, sizeof(x));
            count++;
        }
    }
    return count;
}

int main()
{
    char fname[100];                        // ім'я першого файлу
    char gname[100];                        // ім'я другого файлу

    cout << "enter file name 1: "; cin >> fname;
    CreateBIN(fname);
    cout << "file 1:" << endl;
    PrintBIN(fname);

    cout << "enter file name 2: "; cin >> gname;
    int count = ProcessBIN(fname, gname);
    cout << "file 2:" << endl;
    PrintBIN(gname);
    cout << "copied: " << count << endl;

    return 0;
}