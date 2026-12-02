#define _CRT_SECURE_NO_WARNINGS
/* Лабораторна робота № 11.1. Пошук символів у текстовому файлі
   Варіант 9: з'ясувати, чи є у файлі четвірка сусідніх однакових символів */
#include <stdio.h>
#include <string.h>

   /* Чи є в рядку s чотири сусідні однакові символи */
int HasFourEqualInString(const char* s)
{
    size_t n = strlen(s);
    size_t i;
    for (i = 0; i + 3 < n; i++)
        if (s[i] == s[i + 1] && s[i] == s[i + 2] && s[i] == s[i + 3])
            return 1;
    return 0;
}

/* Чи є в текстовому файлі fname четвірка сусідніх однакових символів
   (символи вважаються сусідніми в межах одного рядка файлу).
   Повертає 1 – є, 0 – немає, -1 – файл не вдалося відкрити */
int HasFourEqualInFile(const char* fname)
{
    FILE* f = fopen(fname, "r");   /* відкрили вже існуючий файл для зчитування */
    int ch;                        /* поточний прочитаний символ */
    int prev = EOF;                /* попередній символ у поточному рядку */
    int run = 0;                   /* довжина серії однакових символів, що закінчується на prev */

    if (f == NULL)
        return -1;

    while ((ch = fgetc(f)) != EOF) /* поки можна прочитати символ */
    {
        if (ch == '\n')            /* кінець рядка – серія переривається */
        {
            prev = EOF;
            run = 0;
            continue;
        }
        if (ch == prev)
            run++;                 /* серія продовжується */
        else
            run = 1;               /* починається нова серія */
        prev = ch;

        if (run == 4)              /* четвірку знайдено – далі шукати не потрібно */
        {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int main(void)
{
    char fname[100];               /* ім'я файлу t */
    int res;                       /* результат пошуку */

    printf("enter file name: ");
    scanf("%99s", fname);

    res = HasFourEqualInFile(fname);
    if (res == -1)
        printf("file not found\n");
    else if (res == 1)
        printf("YES: the file contains four equal adjacent characters\n");
    else
        printf("NO: the file does not contain four equal adjacent characters\n");
    return 0;
}