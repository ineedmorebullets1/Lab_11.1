#define _CRT_SECURE_NO_WARNINGS
#include "pch.h"
#include "CppUnitTest.h"
#include <stdio.h>

extern "C" {
#include "C:\Users\aizen\Documents\lab c++\Lab_11\lab_11.1_c\lab_11.1_c\lab_11.1_c.c"  
}
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab6Tests
{
    TEST_CLASS(Tests)
    {
    public:
        // функція IsPair повертає результат як значення
        TEST_METHOD(IsPair_SQ)
        {
            Assert::IsTrue(IsPair('S', 'Q'));
        }

        TEST_METHOD(IsPair_QS)
        {
            Assert::IsTrue(IsPair('Q', 'S'));
        }

        TEST_METHOD(IsPair_Other)
        {
            Assert::IsFalse(IsPair('S', 'S'));
            Assert::IsFalse(IsPair('A', 'B'));
        }

        // функція FileHasPair: файл з парою
        TEST_METHOD(FileHasPair_Yes)
        {
            FILE* f = fopen("test_yes.txt", "w");
            fputs("hello\nabcSQdef\n", f);
            fclose(f);

            Assert::IsTrue(FileHasPair("test_yes.txt"));
            remove("test_yes.txt");
        }

        // функція FileHasPair: файл без пари
        TEST_METHOD(FileHasPair_No)
        {
            FILE* f = fopen("test_no.txt", "w");
            fputs("hello\nabc\n", f);
            fclose(f);

            Assert::IsFalse(FileHasPair("test_no.txt"));
            remove("test_no.txt");
        }
    };
}