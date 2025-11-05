// Lab_7_1.cpp
// Качинський Павло
// Лабораторна робота № 7.1.
// Пошук заданих елементів та впорядкування рядків / стовпчиків матриці.
// Варіант 9

#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

void Create(int** r, const int rowCount, const int colCount, const int Low, const int High, int i = 0, int j = 0);
void Print(int** r, const int rowCount, const int colCount, int i = 0, int j = 0);
void Sort(int** r, const int rowCount, const int colCount, int j0 = 0, int j1 = 0);
void ChangeCols(int** r, const int rowCount, const int col1, const int col2, int i = 0);
void Calc(int** r, const int rowCount, const int colCount, int i = 0, int j = 0, int& S = *(new int(0)), int& k = *(new int(0)));

int main()
{
    srand(static_cast<unsigned int>(time(0)));
    const int Low = -6;
    const int High = 31;
    const int rowCount = 7;
    const int colCount = 5;

    int** r = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        r[i] = new int[colCount];

    Create(r, rowCount, colCount, Low, High);
    Print(r, rowCount, colCount);

    Sort(r, rowCount, colCount);
    Print(r, rowCount, colCount);

    int S = 0;
    int k = 0;
    Calc(r, rowCount, colCount, 0, 0, S, k);
    cout << "S = " << S << endl;
    cout << "k = " << k << endl;

    Print(r, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] r[i];
    delete[] r;

    return 0;
}

void Create(int** r, const int rowCount, const int colCount, const int Low, const int High, int i, int j)
{
    if (i >= rowCount)
        return;

    if (j >= colCount)
    {
        Create(r, rowCount, colCount, Low, High, i + 1, 0);
        return;
    }

    r[i][j] = Low + rand() % (High - Low + 1);
    Create(r, rowCount, colCount, Low, High, i, j + 1);
}

void Print(int** r, const int rowCount, const int colCount, int i, int j)
{
    if (i >= rowCount)
    {
        cout << "------------------------" << endl << endl;
        return;
    }

    if (i == 0 && j == 0)
    {
        cout << "------------------------" << endl;
    }

    if (j == 0)
        cout << "|";

    if (j >= colCount)
    {
        cout << setw(3) << "|" << endl;
        Print(r, rowCount, colCount, i + 1, 0);
        return;
    }

    cout << setw(4) << r[i][j];
    Print(r, rowCount, colCount, i, j + 1);
}

void ChangeCols(int** r, const int rowCount, const int col1, const int col2, int i)
{
    if (i >= rowCount)
        return;

    int tmp = r[i][col1];
    r[i][col1] = r[i][col2];
    r[i][col2] = tmp;

    ChangeCols(r, rowCount, col1, col2, i + 1);
}

void Sort(int** r, const int rowCount, const int colCount, int j0, int j1)
{
    if (j0 >= colCount - 1)
        return;

    if (j1 >= colCount - j0 - 1)
    {
        Sort(r, rowCount, colCount, j0 + 1, 0);
        return;
    }

    if ((r[0][j1] > r[0][j1 + 1]) ||
        (r[0][j1] == r[0][j1 + 1] && r[1][j1] > r[1][j1 + 1]) ||
        (r[0][j1] == r[0][j1 + 1] && r[1][j1] == r[1][j1 + 1] && r[2][j1] < r[2][j1 + 1]))
    {
        ChangeCols(r, rowCount, j1, j1 + 1);
    }

    Sort(r, rowCount, colCount, j0, j1 + 1);
}

void Calc(int** r, const int rowCount, const int colCount, int i, int j, int& S, int& k)
{
    if (i >= rowCount)
        return;

    if (j >= colCount)
    {
        Calc(r, rowCount, colCount, i + 1, 0, S, k);
        return;
    }

    if (r[i][j] > 0 && !(i % 3 == 0 || j % 3 == 0))
    {
        S += r[i][j];
        k++;
        r[i][j] = 0;
    }

    Calc(r, rowCount, colCount, i, j + 1, S, k);
}