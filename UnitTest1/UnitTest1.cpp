#include "pch.h"
#include "CppUnitTest.h"
#include "../Pr7.3.it/Pr7.3.it.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
        TEST_METHOD(Test_ColumnCharacteristic)
        {
            const int rows = 3, cols = 2;
            int** a = new int* [rows];
            for (int i = 0; i < rows; i++)
                a[i] = new int[cols];

           
            a[0][0] = -3; a[0][1] = 1;
            a[1][0] = -2; a[1][1] = 4;
            a[2][0] = -5; a[2][1] = 6;

            int result = ColumnCharacteristic(a, rows, 0);
            Assert::AreEqual(8, result); 

            result = ColumnCharacteristic(a, rows, 1);
            Assert::AreEqual(0, result);

            for (int i = 0; i < rows; i++)
                delete[] a[i];
            delete[] a;
        }
        TEST_METHOD(Test_SortColumnsByCharacteristic)
        {
            const int rows = 2, cols = 2;
            int** a = new int* [rows];
            for (int i = 0; i < rows; i++)
                a[i] = new int[cols];

            // Стовпець 0 має характеристику 8 (−3, −5)
            // Стовпець 1 має характеристику 0
            a[0][0] = -3; a[0][1] = 10;
            a[1][0] = -5; a[1][1] = 20;

            SortColumnsByCharacteristic(a, rows, cols);

            // Після сортування за зростанням
            // стовпець 1 (характеристика 0) має бути першим
            Assert::AreEqual(10, a[0][0]);
            Assert::AreEqual(20, a[1][0]);

            for (int i = 0; i < rows; i++)
                delete[] a[i];
            delete[] a;
        }
        
        TEST_METHOD(Test_SumColumnsWithNegative)
        {
            const int rows = 2, cols = 3;
            int** a = new int* [rows];
            for (int i = 0; i < rows; i++)
                a[i] = new int[cols];

            // Стовпець 0: має від’ємне  додаємо обидва
            // Стовпець 1: без від’ємних  пропускаємо
            // Стовпець 2: має від’ємне  додаємо обидва
            a[0][0] = -2; a[0][1] = 4; a[0][2] = -1;
            a[1][0] = 3;  a[1][1] = 5; a[1][2] = 2;

            int result = SumColumnsWithNegative(a, rows, cols);
            Assert::AreEqual(2, result);

            for (int i = 0; i < rows; i++)
                delete[] a[i];
            delete[] a;
        }




	};
}
