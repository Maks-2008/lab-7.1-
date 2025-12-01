#include "pch.h"
#include "CppUnitTest.h"
#include "../YourProjectName/matrix.h"     // <-- заміни на назву твого проекту

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace MatrixTests
{
    TEST_CLASS(CreateTest)
    {
    public:

        TEST_METHOD(CreateRangeTest)
        {
            int rows = 3, cols = 3;
            int Low = -10, High = 10;

            int** a = new int* [rows];
            for (int i = 0; i < rows; i++)
                a[i] = new int[cols];

            Create(a, 0, 0, rows, cols, Low, High);

            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    Assert::IsTrue(a[i][j] >= Low && a[i][j] <= High);

            for (int i = 0; i < rows; i++)
                delete[] a[i];
            delete[] a;
        }
    };


    TEST_CLASS(ChangeTest)
    {
    public:

        TEST_METHOD(ChangeSwapRows)
        {
            int rows = 2, cols = 3;
            int** a = new int* [rows];
            for (int i = 0; i < rows; i++)
                a[i] = new int[cols];

            // Matrix:
            // 1 2 3
            // 4 5 6
            int v = 1;
            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    a[i][j] = v++;

            Change(a, 0, 1, cols);

            Assert::AreEqual(4, a[0][0]);
            Assert::AreEqual(5, a[0][1]);
            Assert::AreEqual(6, a[0][2]);

            Assert::AreEqual(1, a[1][0]);
            Assert::AreEqual(2, a[1][1]);
            Assert::AreEqual(3, a[1][2]);

            for (int i = 0; i < rows; i++)
                delete[] a[i];
            delete[] a;
        }
    };


    TEST_CLASS(SortTest)
    {
    public:

        TEST_METHOD(SortMatrix)
        {
            int rows = 3, cols = 3;
            int** a = new int* [rows];
            for (int i = 0; i < rows; i++)
                a[i] = new int[cols];

            // критерії сортування:
            // 1) a[][0] — за зростанням
            // 2) якщо рівні — a[][1] за спаданням
            // 3) якщо рівні — a[][2] за зростанням

            a[0][0] = 5; a[0][1] = 1;  a[0][2] = 7;
            a[1][0] = 2; a[1][1] = 10; a[1][2] = 5;
            a[2][0] = 5; a[2][1] = 0;  a[2][2] = 9;

            Sort(a, rows, cols, 0, 0);

            // очікуємо:
            // [2, 10, ...]
            // [5, 1, ...]
            // [5, 0, ...]
