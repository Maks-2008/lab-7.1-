#include <iostream>
#include <iomanip>
#include <time.h>
using namespace std;

void Create(int** a, int row, int col, const int rowCount, const int colCount, int Low, int High);
void Print(int** a, int row, int col, const int rowCount, const int colCount);
void Sort(int** a, int rowCount, int colCount, int pass, int index);
void Change(int** a, const int row1, const int row2, const int colCount);
void Calc(int** a, int row, int col, const int rowCount, const int colCount, int& S, int& k);

int main()
{
    srand((unsigned)time(NULL));

    int Low = -42;
    int High = 51;
    int rowCount = 7;
    int colCount = 6;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    Create(a, 0, 0, rowCount, colCount, Low, High);
    Print(a, 0, 0, rowCount, colCount);

    Sort(a, rowCount, colCount, 0, 0);
    Print(a, 0, 0, rowCount, colCount);

    int S = 0, k = 0;
    Calc(a, 0, 0, rowCount, colCount, S, k);

    cout << "S = " << S << endl;
    cout << "k = " << k << endl;

    Print(a, 0, 0, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

// ---------------------- Рекурсивне створення ----------------------

void Create(int** a, int row, int col, const int rowCount, const int colCount, int Low, int High)
{
    if (row == rowCount) return;

    a[row][col] = Low + rand() % (High - Low + 1);

    if (col < colCount - 1)
        Create(a, row, col + 1, rowCount, colCount, Low, High);
    else
        Create(a, row + 1, 0, rowCount, colCount, Low, High);
}

// ---------------------- Рекурсивний друк ----------------------

void Print(int** a, int row, int col, const int rowCount, const int colCount)
{
    if (row == rowCount) {
        cout << endl;
        return;
    }

    cout << setw(5) << a[row][col];

    if (col < colCount - 1)
        Print(a, row, col + 1, rowCount, colCount);
    else {
        cout << endl;
        Print(a, row + 1, 0, rowCount, colCount);
    }
}

// ---------------------- Рекурсивне сортування (Bubble Sort) ----------------------

void Sort(int** a, int rowCount, int colCount, int pass, int index)
{
    if (pass == rowCount - 1) return;

    if (index < rowCount - pass - 1)
    {
        if (
            (a[index][0] > a[index + 1][0]) ||                                 // ↑
            (a[index][0] == a[index + 1][0] && a[index][1] < a[index + 1][1]) ||// ↓
            (a[index][0] == a[index + 1][0] &&
                a[index][1] == a[index + 1][1] &&
                a[index][2] > a[index + 1][2])                                     // ↑
            )
            Change(a, index, index + 1, colCount);

        Sort(a, rowCount, colCount, pass, index + 1);
    }
    else
        Sort(a, rowCount, colCount, pass + 1, 0);
}

// ---------------------- Заміна рядків ----------------------

void Change(int** a, const int row1, const int row2, const int colCount)
{
    int tmp;
    for (int j = 0; j < colCount; j++)
    {
        tmp = a[row1][j];
        a[row1][j] = a[row2][j];
        a[row2][j] = tmp;
    }
}

// ---------------------- Рекурсивний підрахунок ----------------------

void Calc(int** a, int row, int col, const int rowCount, const int colCount, int& S, int& k)
{
    if (row == rowCount) return;

    // критерій: всі, крім додатних кратних 5
    if (!(a[row][col] > 0 && a[row][col] % 5 == 0))
    {
        S += a[row][col];
        k++;
        a[row][col] = 0;
    }

    if (col < colCount - 1)
        Calc(a, row, col + 1, rowCount, colCount, S, k);
    else
        Calc(a, row + 1, 0, rowCount, colCount, S, k);
}
