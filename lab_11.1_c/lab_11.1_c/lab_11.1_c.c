#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdbool.h>

/* Функція, яка перевіряє, чи утворюють два символи пару "SQ" або "QS" */
bool IsPair(int first, int second)
{
    return (first == 'S' && second == 'Q') || (first == 'Q' && second == 'S');
}

/* Функція, яка перевіряє, чи вдалося відкрити файл */
bool FileExists(const char* fname)
{
    FILE* f = fopen(fname, "r");
    if (f == NULL)
        return false;
    fclose(f);
    return true;
}

/* Функція, яка перевіряє, чи є у файлі пара сусідніх букв "SQ" або "QS" */
bool FileHasPair(const char* fname)
{
    FILE* f = fopen(fname, "r");
    int c;
    int prev = 0;

    if (f == NULL)
        return false;

    while ((c = fgetc(f)) != EOF)
    {
        if (c == '\n')
            prev = 0;
        else
        {
            if (IsPair(prev, c))
            {
                fclose(f);
                return true;
            }
            prev = c;
        }
    }

    fclose(f);
    return false;
}

int main()
{
    char fname[100];

    printf("enter file name: ");
    scanf("%99s", fname);

    if (!FileExists(fname))
    {
        printf("file not found\n");
        return 1;
    }

    if (FileHasPair(fname))
        printf("Yes: the file contains \"SQ\" or \"QS\"\n");
    else
        printf("No: the file does not contain \"SQ\" or \"QS\"\n");

    return 0;
}