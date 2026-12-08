#include "pch.h"
#include "CppUnitTest.h"
#pragma warning(disable : 4996)
#include "../12.1C/12.1C.c"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest121
{
    TEST_CLASS(UnitTest121)
    {
    public:

        TEST_METHOD(TestProcessBIN)
        {
            double a[5] = { -2.5, 0, 1, 10.5, -1 };
            FILE* f = fopen("test_f.dat", "wb");    // готуємо вхідний файл
            fwrite(a, sizeof(double), 5, f);
            fclose(f);

            int count = ProcessBIN("test_f.dat", "test_g.dat");

            Assert::AreEqual(2, count);             // додатних чисел має бути 2
        }
    };
}