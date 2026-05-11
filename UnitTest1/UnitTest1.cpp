#include "pch.h"
#include "CppUnitTest.h"
#include "../lab6.7/Array.h" 
#include "../lab6.7/Array.cpp" 
#include "../lab6.7/main.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;



namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        // 1. Тест успішного знаходження послідовності алгоритмом my_search
        TEST_METHOD(TestSearch_Found)
        {
            Array mainArr(5);
            mainArr[0] = 1.0; mainArr[1] = 2.0; mainArr[2] = 3.0;
            mainArr[3] = 4.0; mainArr[4] = 5.0;

            Array subArr(2);
            subArr[0] = 3.0; subArr[1] = 4.0;

            Array::iterator it = my_search(mainArr.begin(), mainArr.end(), subArr.begin(), subArr.end());

            // Перевіряємо, що ітератор не вказує на кінець (тобто знайдено)
            Assert::IsTrue(it != mainArr.end());
            // Перевіряємо, що знайдене значення відповідає очікуваному
            Assert::AreEqual(3.0, *it);
        }

        // 2. Тест ситуації, коли послідовність не знайдена алгоритмом my_search
        TEST_METHOD(TestSearch_NotFound)
        {
            Array mainArr(4);
            mainArr[0] = 1.0; mainArr[1] = 2.0; mainArr[2] = 3.0; mainArr[3] = 4.0;

            Array subArr(2);
            subArr[0] = 5.0; subArr[1] = 6.0;

            Array::iterator it = my_search(mainArr.begin(), mainArr.end(), subArr.begin(), subArr.end());

            // Очікуємо, що повернеться end() ітератор
            Assert::IsTrue(it == mainArr.end());
        }

        // 3. Тест успішного пошуку з використанням функтора (тільки серед парних чисел)
        TEST_METHOD(TestSearchIf_Even_Found)
        {
            Array mainArr(6);
            mainArr[0] = 1.0; // непарне
            mainArr[1] = 2.0; // парне
            mainArr[2] = 3.0; // непарне
            mainArr[3] = 4.0; // парне
            mainArr[4] = 5.0; // непарне
            mainArr[5] = 6.0; // парне
            // Парні числа утворюють послідовність: 2.0, 4.0, 6.0

            Array subArr(2);
            subArr[0] = 4.0;
            subArr[1] = 6.0;

            Even<double> even_pred;
            Array::iterator it = my_search_if(mainArr.begin(), mainArr.end(), subArr.begin(), subArr.end(), even_pred);

            // Очікуємо знайти 4.0 (яке знаходиться за індексом 3)
            Assert::IsTrue(it != mainArr.end());
            Assert::AreEqual(4.0, *it);
        }

        // 4. Тест ситуації, коли my_search_if не знаходить послідовності
        TEST_METHOD(TestSearchIf_Even_NotFound)
        {
            Array mainArr(4);
            mainArr[0] = 2.0;
            mainArr[1] = 4.0;
            mainArr[2] = 8.0;
            mainArr[3] = 10.0;

            Array subArr(2);
            subArr[0] = 4.0;
            subArr[1] = 10.0; // Поруч з 4 стоїть 8, а не 10

            Even<double> even_pred;
            Array::iterator it = my_search_if(mainArr.begin(), mainArr.end(), subArr.begin(), subArr.end(), even_pred);

            Assert::IsTrue(it == mainArr.end());
        }
    };
}