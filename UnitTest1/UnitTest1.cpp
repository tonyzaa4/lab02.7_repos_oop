#include "pch.h"
#include "CppUnitTest.h"
#include "../lab_2.7/LongLong.h"
#include "../lab_2.7/LongLong.cpp"
#include "../lab_2.7/Money.h"
#include "../lab_2.7/Money.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace MoneyTests
{
    TEST_CLASS(MoneyTests)
    {
    public:

        TEST_METHOD(TestAddition)
        {
            LongLong h1(0, 50); Money m1(h1, 80); // 50.80
            LongLong h2(0, 20); Money m2(h2, 30); // 20.30

            Money res = m1 + m2; // Має бути 71.10
            Assert::AreEqual(71ul, res.getHryvnia().getLow());
            Assert::AreEqual((unsigned char)10, res.getKopeck());
        }

        TEST_METHOD(TestDivision_SumBySum)
        {
            LongLong h1(0, 100); Money m1(h1, 0); // 100.00
            LongLong h2(0, 20);  Money m2(h2, 0); // 20.00

            double res = m1 / m2; // 100.00 / 20.00 = 5.0
            Assert::AreEqual(5.0, res, 0.001); // Останній параметр - це допустима похибка для double
        }

        TEST_METHOD(TestDivision_SumByNumber)
        {
            LongLong h1(0, 50); Money m1(h1, 0); // 50.00

            Money res = m1 / 2.0; // Має бути 25.00
            Assert::AreEqual(25ul, res.getHryvnia().getLow());
            Assert::AreEqual((unsigned char)0, res.getKopeck());
        }

        TEST_METHOD(TestComparisons)
        {
            LongLong h1(0, 10); Money smallSum(h1, 50); // 10.50
            LongLong h2(0, 10); Money sameSum(h2, 50);  // 10.50
            LongLong h3(0, 20); Money bigSum(h3, 0);    // 20.00

            // Перевірка == та !=
            Assert::IsTrue(smallSum == sameSum);
            Assert::IsTrue(smallSum != bigSum);

            // Перевірка > та <
            Assert::IsTrue(bigSum > smallSum);
            Assert::IsTrue(smallSum < bigSum);

            // Перевірка >= та <=
            Assert::IsTrue(smallSum <= sameSum);
            Assert::IsTrue(bigSum >= sameSum);
        }

        TEST_METHOD(TestIncrement)
        {
            LongLong h1(0, 10); Money m1(h1, 99); // 10.99
            ++m1;                                 // Має стати 11.00

            Assert::AreEqual(11ul, m1.getHryvnia().getLow());
            Assert::AreEqual((unsigned char)0, m1.getKopeck());
        }
    };
}