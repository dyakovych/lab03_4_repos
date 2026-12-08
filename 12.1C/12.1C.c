// Lab_12_1.c
// Лабораторна робота № 12.1. Бінарні файли. Варіант 9
#define _CRT_SECURE_NO_WARNINGS             // щоб Visual Studio дозволяла fopen, scanf
#include <stdio.h>
#include <stdlib.h>

void CreateBIN(const char* fname)           // створення файлу дійсних чисел
{
    FILE* f = fopen(fname, "wb");           // відкрили файл для запису
    if (f == NULL) { printf("cannot open file\n"); exit(1); }

    double x;                               // введене число
    char ch;                                // чи продовжувати введення

    do
    {
        printf("enter number: "); scanf("%lf", &x);
        fwrite(&x, sizeof(x), 1, f);        // записали число у файл
        printf("continue? (y/n): "); scanf(" %c", &ch);
    } while (ch == 'y' || ch == 'Y');
    printf("\n");
    fclose(f);
}

void PrintBIN(const char* fname)            // виведення файлу на екран
{
    FILE* f = fopen(fname, "rb");           // відкрили файл для зчитування
    if (f == NULL) { printf("cannot open file\n"); exit(1); }

    double x;
    while (fread(&x, sizeof(x), 1, f) == 1) // поки можна прочитати число
        printf("%g\n", x);
    printf("\n");
    fclose(f);
}

// переписує з файлу fname у файл gname аргументи функції lg x (x > 0),
// повертає кількість переписаних чисел
int ProcessBIN(const char* fname, const char* gname)
{
    FILE* f = fopen(fname, "rb");
    FILE* g = fopen(gname, "wb");
    if (f == NULL || g == NULL) { printf("cannot open file\n"); exit(1); }

    double x;
    int count = 0;

    while (fread(&x, sizeof(x), 1, f) == 1)
    {
        if (x > 0)                          // lg x визначений лише для x > 0
        {
            fwrite(&x, sizeof(x), 1, g);
            count++;
        }
    }
    fclose(f);
    fclose(g);
    return count;
}

int main()
{
    char fname[100];                        // ім'я першого файлу
    char gname[100];                        // ім'я другого файлу

    printf("enter file name 1: "); scanf("%99s", fname);
    CreateBIN(fname);
    printf("file 1:\n");
    PrintBIN(fname);

    printf("enter file name 2: "); scanf("%99s", gname);
    int count = ProcessBIN(fname, gname);
    printf("file 2:\n");
    PrintBIN(gname);
    printf("copied: %d\n", count);

    return 0;
}