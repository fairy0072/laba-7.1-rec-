#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

// Прототип Calc — можна залишити. Головне: компоновщик (linker) повинен бачити реалізацію.
void Calc(int** a, const int rowCount, const int colCount, int& S, int& k, int i = 0, int j = 0);

namespace UnitTest71it
{
    TEST_CLASS(UnitTest71it)
    {
    public:

        TEST_METHOD(TestMethod_Calc_basic)
        {
            const int rowCount = 2;
            const int colCount = 2;

            // Виділяємо матрицю 2x2
            int** a = new int* [rowCount];
            for (int r = 0; r < rowCount; ++r)
                a[r] = new int[colCount];

            // Встановлюємо значення:
            // [0][0] = 3   -> 3 > 0  => буде враховано
            // [0][1] = 5   -> 5 > 0  => буде враховано
            // [1][0] = -4  -> -4 % 3 != 0 => буде враховано (у C++ залишок буде -1)
            // [1][1] = 0   -> 0 > 0 false, 0 % 3 == 0 => НЕ враховується
            a[0][0] = 3;
            a[0][1] = 5;
            a[1][0] = -4;
            a[1][1] = 0;

            int S = 0;
            int k = 0;

            // Викликаємо функцію (початкові i,j = 0)
            Calc(a, rowCount, colCount, S, k, 0, 0);

            // За логікою Calc: будуть враховані 3, 5, -4 -> сума = 3+5-4 = 4, кількість = 3
            Assert::AreEqual(4, S);
            Assert::AreEqual(3, k);

            // Перевіряємо, що відповідні елементи стали 0
            Assert::AreEqual(0, a[0][0]); // 3 було >0 -> замінено
            Assert::AreEqual(0, a[0][1]); // 5 -> замінено
