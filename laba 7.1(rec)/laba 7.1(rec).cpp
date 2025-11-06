// Lab_7_1rec.cpp
// <Івашкеич Дар'я>
// Лабораторна робота №7.1 (рекурсивний спосіб)
// Пошук заданих елементів та впорядкування рядків / стовпчиків матриці
// Варіант 8 (рекурсивний)

#include <iostream>
#include <iomanip>
#include <time.h>
using namespace std;

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High, int i = 0, int j = 0);
void Print(int** a, const int rowCount, const int colCount, int i = 0, int j = 0);
void Calc(int** a, const int rowCount, const int colCount, int& S, int& k, int i = 0, int j = 0);
void Change(int** a, const int rowCount, const int col1, const int col2, int i = 0);
void Sort(int** a, const int rowCount, const int colCount, int j0 = 0, int j1 = 0);

int main()
{
    srand((unsigned)time(NULL));

    const int Low = -12; // Мінімальне значення елементів
    const int High = 37; // Максимальне значення елементів
    const int rowCount = 7; // Кількість рядків
    const int colCount = 9; // Кількість стовпців


    // Виділення пам’яті під матрицю
    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    Create(a, rowCount, colCount, Low, High);
    cout << "First masyv:" << endl;
    Print(a, rowCount, colCount);

    int S = 0; // сума
    int k = 0; // кількість
    Calc(a, rowCount, colCount, S, k);
    cout << "Suma = " << S << endl; 
    cout << "Kilkist = " << k << endl;
    cout << "Arter revers:" << endl;
    Print(a, rowCount, colCount);

    Sort(a, rowCount, colCount);
    cout << "M after sort:" << endl;
    Print(a, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}


void Create(int** a, const int rowCount, const int colCount, const int Low, const int High, int i, int j) // Рекурсивне створення матриці
{
    if (i >= rowCount) // Якщо рядки закінчилися → вихід
        return;
    a[i][j] = Low + rand() % (High - Low + 1);
    if (j < colCount - 1)  // Рух по стовпцях
        Create(a, rowCount, colCount, Low, High, i, j + 1);
    else
        Create(a, rowCount, colCount, Low, High, i + 1, 0);
}


void Print(int** a, const int rowCount, const int colCount, int i, int j) // Рекурсивний вивід матриці
{
    if (i >= rowCount)
    {
        cout << endl;
        return;
    }
    cout << setw(5) << a[i][j];
    if (j < colCount - 1)
        Print(a, rowCount, colCount, i, j + 1);
    else
    {
        cout << endl;
        Print(a, rowCount, colCount, i + 1, 0);
    }
}

void Calc(int** a, const int rowCount, const int colCount, int& S, int& k, int i, int j) // Рекурсивне обчислення суми і кількості

{
    if (i >= rowCount)
        return;

    if (a[i][j] > 0 || a[i][j] % 3 != 0)
    {
        S += a[i][j];
        k++;
        a[i][j] = 0;
    }

    if (j < colCount - 1)
        Calc(a, rowCount, colCount, S, k, i, j + 1);
    else
        Calc(a, rowCount, colCount, S, k, i + 1, 0);
}


void Change(int** a, const int rowCount, const int col1, const int col2, int i) // Обмін двох стовпчиків
{
    if (i >= rowCount)
        return;

    int tmp = a[i][col1];
    a[i][col1] = a[i][col2];
    a[i][col2] = tmp;

    Change(a, rowCount, col1, col2, i + 1);
}


void Sort(int** a, const int rowCount, const int colCount, int j0, int j1) // Рекурсивне сортування стовпчиків
{
    if (j0 >= colCount - 1)
        return;

    if (j1 >= colCount - j0 - 1)
    {
        Sort(a, rowCount, colCount, j0 + 1, 0);
        return;
    }

    if ((a[0][j1] > a[0][j1 + 1]) ||
        (a[0][j1] == a[0][j1 + 1] && a[1][j1] > a[1][j1 + 1]) ||
        (a[0][j1] == a[0][j1 + 1] && a[1][j1] == a[1][j1 + 1] && a[2][j1] > a[2][j1 + 1]))
        Change(a, rowCount, j1, j1 + 1);

    Sort(a, rowCount, colCount, j0, j1 + 1);
}
