#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Функція, яка перевіряє, чи містить рядок пару сусідніх букв "SQ" або "QS"
bool LineHasPair(const string& s)
{
    return s.find("SQ") != string::npos || s.find("QS") != string::npos;
}

// Функція, яка перевіряє, чи є у файлі пара сусідніх букв "SQ" або "QS"
bool FileHasPair(const char* fname)
{
    ifstream fin(fname);
    string s;
    while (getline(fin, s))
        if (LineHasPair(s))
            return true;
    return false;
}

// Функція, яка перевіряє, чи вдалося відкрити файл
bool FileExists(const char* fname)
{
    ifstream fin(fname);
    return fin.is_open();
}

int main()
{
    char fname[100];
    cout << "enter file name: ";
    cin >> fname;

    if (!FileExists(fname))
    {
        cout << "file not found" << endl;
        return 1;
    }

    if (FileHasPair(fname))
        cout << "Yes: the file contains \"SQ\" or \"QS\"" << endl;
    else
        cout << "No: the file does not contain \"SQ\" or \"QS\"" << endl;

    return 0;
}