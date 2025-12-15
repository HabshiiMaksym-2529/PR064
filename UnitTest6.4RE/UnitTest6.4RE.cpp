#include "pch.h"
#include "CppUnitTest.h"
#include "E:\Документи\навчання\Pr6.x\PR064\PR064RE\Pr6.4RE\Pr6.4RE.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest64RE
{
	TEST_CLASS(UnitTest64RE)
	{
	public:
		
        TEST_METHOD(Test_FindMaxAbsIndex)
        {
            double a[] = { -2.0, 3.5, -4.2, 4.1, 0.0 };
            Assert::AreEqual(2, FindMaxAbsIndex(a, (int)(sizeof(a) / sizeof(a[0]))));
        }

        TEST_METHOD(Test_SumBetweenPositives)
        {
            double a[] = { -5.0, 1.0, -3.0, 0.0, 2.0, 10.0 };
            double res = SumBetweenPositives(a, (int)(sizeof(a) / sizeof(a[0])));
            Assert::AreEqual(-3.0, res, 1e-9);
        }
	};
}
