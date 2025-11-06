#include "pch.h"
#include "CppUnitTest.h"
#include "../laba7_1rec/laba7_1rec.cpp"
#include "../UnitTest7.1(rec)/UnitTest7.1(rec).cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest71rec
{
	TEST_CLASS(UnitTest71rec)
	{
	public:

		TEST_METHOD(TestCalc)
		{
			const int rowCount = 2;
			const int colCount = 3;

			int** a = new int* [rowCount];
			for (int i = 0; i < rowCount; i++)
				a[i] = new int[colCount];

			a[0][0] = 1;
			a[0][1] = -3;
			a[0][2] = 4;
			a[1][0] = -6;
			a[1][1] = 0;
			a[1][2] = 9;

			int S = 0;
			int k = 0;

			// рекурсивний виклик
			Calc(a, rowCount, colCount, 0, 0, S, k);

			Assert::AreEqual(5, S);
			Assert::AreEqual(2, k);

			for (int i = 0; i < rowCount; i++)
				delete[] a[i];
			delete[] a;
		}
	};
}
