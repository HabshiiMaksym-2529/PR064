#include "pch.h"
#include "CppUnitTest.h"
#include "E:\Документи\навчання\Pr6.x\PR064\PR064IT\Pr6.4IT\Pr6.4IT.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest64IT
{
	TEST_CLASS(UnitTest64IT)
	{
	public:

		TEST_METHOD(TestMaxAbsElement)
		{
			double a[] = { -1.0, 2.5, -3.0, 0.0, 1.2 };
			int n = sizeof(a) / sizeof(a[0]);

			double result = MaxAbsElement(a, n);

			Assert::AreEqual(3.0, result, 1e-9);
		}

		TEST_METHOD(TestSum)
		{
			{
				double a[] = { -1,  2,  -3,  -4,  5,   6 };
				int n = sizeof(a) / sizeof(a[0]);

				double sum = 0.0;
				bool hasTwoPositives = Sum(a, n, sum);

				Assert::IsTrue(hasTwoPositives);
				Assert::AreEqual(-7.0, sum, 1e-9);
			}
		};
	};
}
