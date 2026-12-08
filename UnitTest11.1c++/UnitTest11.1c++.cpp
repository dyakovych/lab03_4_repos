#include "pch.h"
#include "CppUnitTest.h"
#define UNIT_TEST
#include "../11.1/11.1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
    TEST_CLASS(UnitTest)
    {
    public:
        TEST_METHOD(FourEqualFound)

        {
            ofstream f("t1.txt");
            f << "hello world\nabc aaaa def\n";
            f.close();
            Assert::IsTrue(HasFourEqualInFile("t1.txt"));
        }

        TEST_METHOD(NoFourEqual)
        {
            ofstream f("t2.txt");
            f << "aaa\naaa\nabab\n";
            f.close();
            Assert::IsFalse(HasFourEqualInFile("t2.txt"));
        }
    };
}