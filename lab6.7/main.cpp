#include "Array.h"
#include <iostream>
#include <windows.h>

using namespace std;

// --- Інтерфейс, що описує функтори (унарні предикати) ---
template<class T>
class Predicate
{
public:
    virtual bool operator () (T x) = 0;
};

// --- Реалізація функтора: перевірка, чи значення додатне ---
template<class T>
class Positive : public Predicate<T>
{
public:
    virtual bool operator () (T x) override
    {
        return x > 0;
    }
};

// --- Реалізація функтора: перевірка, чи значення парне ---
// (адаптовано для double шляхом приведення до int)
template<class T>
class Even : public Predicate<T>
{
public:
    virtual bool operator () (T x) override
    {
        return static_cast<int>(x) % 2 == 0;
    }
};

// =====================================================================
// 1. Алгоритм пошуку серед ВСІХ елементів
// Шукає перше входження послідовності [begin2, end2) у [begin1, end1)
// =====================================================================
template<class It1, class It2>
It1 my_search(It1 begin1, It1 end1, It2 begin2, It2 end2)
{
    if (begin2 == end2) return begin1;

    for (It1 i = begin1; i < end1; ++i)
    {
        It1 it1 = i;
        It2 it2 = begin2;

        while (it1 < end1 && it2 < end2 && *it1 == *it2)
        {
            ++it1;
            ++it2;
        }

        if (it2 == end2) return i; // Знайшли входження
    }
    return end1; // Не знайшли
}

// =====================================================================
// 2. Алгоритм пошуку серед ТИХ елементів, ЯКІ ЗАДОВОЛЬНЯЮТЬ УМОВІ
// Шукає входження, ігноруючи елементи, для яких предикат повертає false
// =====================================================================
template<class It1, class It2, class T>
It1 my_search_if(It1 begin1, It1 end1, It2 begin2, It2 end2, Predicate<T>& p)
{
    if (begin2 == end2) return begin1;

    for (It1 i = begin1; i < end1; ++i)
    {
        if (!p(*i)) continue; // Починаємо перевірку лише якщо елемент задовольняє умову

        It1 it1 = i;
        It2 it2 = begin2;
        bool match = true;

        while (it2 < end2)
        {
            // Пропускаємо елементи основної послідовності, які не задовольняють умову
            while (it1 < end1 && !p(*it1))
            {
                ++it1;
            }

            // Якщо дійшли до кінця першої послідовності або елементи не співпадають
            if (it1 == end1 || *it1 != *it2)
            {
                match = false;
                break;
            }

            ++it1;
            ++it2;
        }

        if (match && it2 == end2) return i; // Повертаємо ітератор на початок знайденої послідовності
    }
    return end1;
}

// --- Демонстрація роботи алгоритмів ---
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    try
    {
        // Створюємо основний масив (контейнер)
        Array mainArray(10);
        mainArray[0] = -1;
        mainArray[1] = 2;  // Парне
        mainArray[2] = 5;  // Непарне
        mainArray[3] = -4; // Парне (але від'ємне)
        mainArray[4] = 4;  // Парне, додатне
        mainArray[5] = -3; // Непарне
        mainArray[6] = 8;  // Парне, додатне
        mainArray[7] = 9;  // Непарне
        mainArray[8] = 10; // Парне
        mainArray[9] = 12; // Парне

        cout << "Основний масив: " << mainArray;

        // Послідовність для звичайного пошуку
        Array subArray1(3);
        subArray1[0] = 5;
        subArray1[1] = -4;
        subArray1[2] = 4;
        cout << "Шукаємо точну послідовність: " << subArray1;

        Array::iterator res1 = my_search(mainArray.begin(), mainArray.end(), subArray1.begin(), subArray1.end());
        if (res1 != mainArray.end())
            cout << "=> Знайдено! Починається зі значення: " << *res1 << "\n\n";
        else
            cout << "=> Не знайдено.\n\n";

        // Послідовність для пошуку з умовою (шукаємо серед ПАРНИХ чисел)
        // В основному масиві парні числа: 2, -4, 4, 8, 10, 12
        Array subArray2(2);
        subArray2[0] = 4;
        subArray2[1] = 8;

        Even<double> even_pred; // Функтор для перевірки на парність
        cout << "Шукаємо послідовність " << subArray2 << "серед ПАРНИХ елементів (ігноруючи непарні)...\n";

        Array::iterator res2 = my_search_if(mainArray.begin(), mainArray.end(), subArray2.begin(), subArray2.end(), even_pred);
        if (res2 != mainArray.end())
            cout << "=> Знайдено! Починається зі значення: " << *res2 << "\n\n";
        else
            cout << "=> Не знайдено.\n\n";


        // Послідовність для пошуку з умовою (шукаємо серед ДОДАТНИХ чисел)
        // В основному масиві додатні числа: 2, 5, 4, 8, 9, 10, 12
        Array subArray3(3);
        subArray3[0] = 4;
        subArray3[1] = 8;
        subArray3[2] = 9;

        Positive<double> pos_pred; // Функтор для перевірки на додатні числа
        cout << "Шукаємо послідовність " << subArray3 << "серед ДОДАТНИХ елементів (ігноруючи від'ємні)...\n";

        Array::iterator res3 = my_search_if(mainArray.begin(), mainArray.end(), subArray3.begin(), subArray3.end(), pos_pred);
        if (res3 != mainArray.end())
            cout << "=> Знайдено! Починається зі значення: " << *res3 << "\n\n";
        else
            cout << "=> Не знайдено.\n\n";
    }
    catch (const exception& e)
    {
        cerr << "Помилка: " << e.what() << endl;
    }

    return 0;
}