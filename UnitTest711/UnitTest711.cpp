#include "pch.h"
#include "CppUnitTest.h"
#include "../laba 7.1(rec)/laba 7.1(rec).cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest71Rec
{
	TEST_CLASS(UnitTest71Rec)
	{
	public:

		TEST_METHOD(TestCalc)
		{
			const int rowCount = 2;
			const int colCount = 3;

			int** a = new int* [rowCount];
			for (int i = 0; i < rowCount; i++)
				a[i] = new int[colCount];

			a[0][0] = 6;
			a[0][1] = -3;
			a[0][2] = 1;
			a[1][0] = 0;
			a[1][1] = 9;
			a[1][2] = 4;

			int S = 0;
			int k = 0;

			Calc(a, rowCount, colCount, S, k);

			Assert::AreEqual(20, S);
			Assert::AreEqual(4, k);

			Assert::AreEqual(0, a[0][0]);
			Assert::AreEqual(-3, a[0][1]);
			Assert::AreEqual(0, a[0][2]);
			Assert::AreEqual(0, a[1][0]);
			Assert::AreEqual(0, a[1][1]);
			Assert::AreEqual(0, a[1][2]);

			for (int i = 0; i < rowCount; i++) delete[] a[i];
			delete[] a;
		}

		TEST_METHOD(TestSort)
		{
			const int rowCount = 3;
			const int colCount = 3;

			int** a = new int* [rowCount];
			for (int i = 0; i < rowCount; i++)
				a[i] = new int[colCount];

			a[0][0] = 4; a[0][1] = 1; a[0][2] = 3;
			a[1][0] = 9; a[1][1] = 5; a[1][2] = 6;
			a[2][0] = 7; a[2][1] = 2; a[2][2] = 8;

			Sort(a, rowCount, colCount);

			Assert::AreEqual(1, a[0][0]);
			Assert::AreEqual(3, a[0][1]);
			Assert::AreEqual(4, a[0][2]);

			Assert::AreEqual(5, a[1][0]);
			Assert::AreEqual(6, a[1][1]);
			Assert::AreEqual(9, a[1][2]);

			Assert::AreEqual(2, a[2][0]);
			Assert::AreEqual(8, a[2][1]);
			Assert::AreEqual(7, a[2][2]);

			for (int i = 0; i < rowCount; i++) delete[] a[i];
			delete[] a;
		}
	};
}
