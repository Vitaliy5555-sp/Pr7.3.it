#include <iostream>
#include <iomanip>
#include <cmath>
#include <Windows.h>
using namespace std;

// --- Прототипи ---
void Input(int** a, const int rowCount, const int colCount);
void Print(int** a, const int rowCount, const int colCount);

int ColumnCharacteristic(int** a, const int rowCount, const int colNo);
void SortColumnsByCharacteristic(int** a, const int rowCount, const int colCount);
int SumColumnsWithNegative(int** a, const int rowCount, const int colCount);

// --- Головна функція ---
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int rowCount, colCount;
    cout << "rowCount = "; cin >> rowCount;
    cout << "colCount = "; cin >> colCount;

    int Low = -10, High = 10;
    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    cout << "Введіть елементи матриці:"<<endl;
    Input(a, rowCount, colCount);

    cout << "Початкова матриця:"<<endl;
    Print(a, rowCount, colCount);

    SortColumnsByCharacteristic(a, rowCount, colCount);

    cout << "Матриця після сортування стовпців за характеристикою (зростанням):" << endl;
    Print(a, rowCount, colCount);

    int sum = SumColumnsWithNegative(a, rowCount, colCount);
    cout << "Сума елементів у стовпцях, що містять хоча б один від’ємний елемент: " << sum << endl;

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}


void Input(int** a, const int rowCount, const int colCount)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
        {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
}

void Print(int** a, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(5) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

// --- 1. Характеристика стовпця ---
int ColumnCharacteristic(int** a, const int rowCount, const int colNo)
{
    int sum = 0;
    for (int i = 0; i < rowCount; i++)
        if (a[i][colNo] < 0 && a[i][colNo] % 2 != 0) // від’ємний і непарний
            sum += abs(a[i][colNo]);
    return sum;
}

// --- 1. Сортування стовпців за характеристикою ---
void SortColumnsByCharacteristic(int** a, const int rowCount, const int colCount)
{
    // Крок 1: створюємо масив характеристик
    int* characteristics = new int[colCount];
    for (int j = 0; j < colCount; j++)
        characteristics[j] = ColumnCharacteristic(a, rowCount, j);

    // Крок 2: сортування стовпців за характеристиками (звичайне "сортування обміном")
    for (int j1 = 0; j1 < colCount - 1; j1++)
    {
        for (int j2 = j1 + 1; j2 < colCount; j2++)
        {
            if (characteristics[j1] > characteristics[j2])
            {
                // Обмін характеристик без swap()
                int tempChar = characteristics[j1];
                characteristics[j1] = characteristics[j2];
                characteristics[j2] = tempChar;

                // Обмін відповідних стовпців матриці
                for (int i = 0; i < rowCount; i++)
                {
                    int temp = a[i][j1];
                    a[i][j1] = a[i][j2];
                    a[i][j2] = temp;
                }
            }
        }
    }

    delete[] characteristics;
}

// --- 2. Сума елементів у стовпцях, що містять хоча б один від’ємний ---
int SumColumnsWithNegative(int** a, const int rowCount, const int colCount)
{
    int total = 0;
    for (int j = 0; j < colCount; j++)
    {
        bool hasNegative = false;
        for (int i = 0; i < rowCount; i++)
            if (a[i][j] < 0)
                hasNegative = true;

        if (hasNegative)
            for (int i = 0; i < rowCount; i++)
                total += a[i][j];
    }
    return total;
}
