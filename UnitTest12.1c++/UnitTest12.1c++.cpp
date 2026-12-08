#include "pch.h"
#include "CppUnitTest.h"
#include "../12.1c++/12.1c++.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest121
{
    TEST_CLASS(UnitTest121)
    {
    public:

        TEST_METHOD(TestProcessBIN)
        {
            double a[5] = { -2.5, 0, 1, 10.5, -1 };
            ofstream f("test_f.dat", ios::binary);
            f.write((char*)a, sizeof(a));
            f.close();

            int count = ProcessBIN("test_f.dat", "test_g.dat");

            Assert::AreEqual(2, count);
        }
    };
}