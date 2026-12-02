#include "pch.h"
#include "CppUnitTest.h"
#include <cstdio>
#include <fstream>

#pragma warning(disable : 4996)
#define UNIT_TEST

extern "C" {
#include "C:\Users\ПАПІЧ\source\repos\11.1с\11.1c.c"
}

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
    TEST_CLASS(UnitTest)
    {
    public:
        TEST_METHOD(HasFourEqualInFileTest)
        {
            std::ofstream f("t1.txt");
            f << "hello world\nabc aaaa def\n";
            f.close();

            Assert::AreEqual(1, HasFourEqualInFile("t1.txt"));
        }
    };
}