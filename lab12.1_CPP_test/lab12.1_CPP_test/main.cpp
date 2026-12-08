#define UNIT_TESTING

#include <iostream>
#include <fstream>
#include <string>
#include <cassert>
#include <cstdio>

#include "../../lab12.1_CPP/lab12.1_CPP/main.cpp"

using namespace std;

void test_copy_latin_cpp()
{
    const char* srcFile = "test_src_cpp.bin";
    const char* dstFile = "test_dst_cpp.bin";

    // Записуємо тестові символи: рівно 5 латинських літер (A, b, c, z, Y)
    const char sample[] = "Abc123!@# zY_90";
    {
        ofstream fout(srcFile, ios::binary);
        for (size_t i = 0; sample[i] != '\0'; i++)
        {
            fout.write((char*)&sample[i], sizeof(char));
        }
    }

    assert(CopyLatinLetters(srcFile, dstFile) == 5);

    // Зчитуємо результуючий файл і перевіряємо точний вміст
    string result;
    {
        ifstream fin(dstFile, ios::binary);
        assert(fin.is_open());
        char c;
        while (fin.read((char*)&c, sizeof(c)))
        {
            result += c;
        }
    }
    assert(result == "AbczY");
    assert(CopyLatinLetters("nonexistent_123.bin", dstFile) == -1);

    remove(srcFile);
    remove(dstFile);
    cout << "All unit tests for Lab 12.1 (C++) passed!" << endl;
}

int main()
{
    test_copy_latin_cpp();
    return 0;
}
