// Лабораторна робота № 11.1. Пошук символів у текстовому файлі
// Варіант 9: з'ясувати, чи є у файлі четвірка сусідніх однакових символів
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Чи є в рядку s чотири сусідні однакові символи
bool HasFourEqualInString(const string& s)
{
    for (size_t i = 0; i + 3 < s.length(); i++)
        if (s[i] == s[i + 1] && s[i] == s[i + 2] && s[i] == s[i + 3])
            return true;
    return false;
}

// Чи є в текстовому файлі fname четвірка сусідніх однакових символів
// (символи вважаються сусідніми в межах одного рядка файлу)
bool HasFourEqualInFile(const char* fname)
{
    ifstream fin(fname);          // відкрили вже існуючий файл для зчитування
    string s;                     // прочитаний рядок
    while (getline(fin, s))       // поки можна прочитати рядок
        if (HasFourEqualInString(s))
            return true;          // четвірку знайдено – далі шукати не потрібно
    return false;
}

int main()
{
    char fname[100];              // ім'я файлу t
    cout << "enter file name: "; cin >> fname;

    ifstream check(fname);
    if (!check)
    {
        cout << "file not found" << endl;
        return 1;
    }
    check.close();

    if (HasFourEqualInFile(fname))
        cout << "YES: the file contains four equal adjacent characters" << endl;
    else
        cout << "NO: the file does not contain four equal adjacent characters" << endl;
    return 0;
}