
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Перевіряє, чи є символ буквою латинського алфавіту
bool IsLatinLetter(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

// Формування бінарного файлу символів із клавіатури
void CreateBinFile(const char* fname)
{
    ofstream fout(fname, ios::binary);
    if (!fout.is_open())
    {
        cout << "Error: cannot create file \"" << fname << "\"." << endl;
        return;
    }

    char ch;
    string s;
    do
    {
        cout << "Enter line of characters: ";
        getline(cin >> ws, s);

        for (size_t i = 0; i < s.length(); i++)
        {
            fout.write((char*)&s[i], sizeof(s[i]));
        }

        cout << "Continue? (y/n): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');
}

// Виведення вмісту бінарного файлу символів на екран
bool PrintBinFile(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin.is_open())
        return false;

    char c;
    cout << "\n--- Content of \"" << fname << "\" ---" << endl;
    while (fin.read((char*)&c, sizeof(c)))
    {
        cout << c << ' ';
    }
    cout << "\n------------------------------\n" << endl;

    return true;
}

// Переписує латинські літери з файлу fname у файл gname
// Повертає кількість записаних літер або -1 у разі помилки відкриття
int CopyLatinLetters(const char* fname, const char* gname)
{
    ifstream fin(fname, ios::binary);
    if (!fin.is_open())
        return -1;

    ofstream fout(gname, ios::binary);
    if (!fout.is_open())
        return -1;

    char c;
    int count = 0;
    while (fin.read((char*)&c, sizeof(c)))
    {
        if (IsLatinLetter(c))
        {
            fout.write((char*)&c, sizeof(c));
            count++;
        }
    }

    return count;
}

#ifndef UNIT_TESTING
int main()
{
    char fname[100];
    char gname[100];

    cout << "Enter input binary file name (e.g. f.bin): ";
    cin >> fname;

    CreateBinFile(fname);
    PrintBinFile(fname);

    cout << "Enter output binary file name (e.g. g.bin): ";
    cin >> gname;

    int copied = CopyLatinLetters(fname, gname);
    if (copied == -1)
    {
        cout << "Error: cannot open files." << endl;
        return 1;
    }

    cout << "Copied Latin letters count: " << copied << endl;
    PrintBinFile(gname);

    return 0;
}
#endif
