#include "pch.h"   // якщо у вашому тестовому проєкті немає pch.h, цей рядок видаліть
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>   // для remove()
#include "C:\Users\aizen\Documents\lab c++\Lab_11\lab_11.1\lab_11.1\lab_11.1.cpp"   // <-- підставте свій шлях

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab6Tests
{
    // допоміжна функція: створює тимчасовий файл з потрібним вмістом
    static void MakeFile(const char* fname, const char* content)
    {
        ofstream fout(fname);
        fout << content;
    }

    TEST_CLASS(LineHasPairTests)
    {
    public:
        TEST_METHOD(FindsSQ)
        {
            Assert::IsTrue(LineHasPair("abcSQdef"));
        }

        TEST_METHOD(FindsQS)
        {
            Assert::IsTrue(LineHasPair("xxQSxx"));
        }

        TEST_METHOD(PairAtStartAndEnd)
        {
            Assert::IsTrue(LineHasPair("SQ"));
            Assert::IsTrue(LineHasPair("QS"));
        }

        TEST_METHOD(NoPair)
        {
            Assert::IsFalse(LineHasPair("hello world"));
        }

        TEST_METHOD(LettersNotAdjacent)
        {
            Assert::IsFalse(LineHasPair("S Q"));
            Assert::IsFalse(LineHasPair("SxQ"));
        }

        TEST_METHOD(CaseSensitive)
        {
            Assert::IsFalse(LineHasPair("sq qs"));
        }

        TEST_METHOD(EmptyLine)
        {
            Assert::IsFalse(LineHasPair(""));
        }
    };

    TEST_CLASS(FileHasPairTests)
    {
    public:
        TEST_METHOD(PairInSecondLine)
        {
            MakeFile("test_t1.txt", "first line\nsecond SQ line\nthird\n");
            Assert::IsTrue(FileHasPair("test_t1.txt"));
            remove("test_t1.txt");
        }

        TEST_METHOD(NoPairInFile)
        {
            MakeFile("test_t2.txt", "abc\ndef\nSS QQ\n");
            Assert::IsFalse(FileHasPair("test_t2.txt"));
            remove("test_t2.txt");
        }

        TEST_METHOD(LettersOnDifferentLinesDoNotCount)
        {
            MakeFile("test_t3.txt", "abcS\nQdef\n");
            Assert::IsFalse(FileHasPair("test_t3.txt"));
            remove("test_t3.txt");
        }

        TEST_METHOD(EmptyFile)
        {
            MakeFile("test_t4.txt", "");
            Assert::IsFalse(FileHasPair("test_t4.txt"));
            remove("test_t4.txt");
        }

        TEST_METHOD(FileDoesNotExist)
        {
            Assert::IsFalse(FileExists("no_such_file_12345.txt"));
        }
    };
}