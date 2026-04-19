#include <iostream>
#include <sstream>
#include <Windows.h>
#include "FractionPub.h"
#include "FractionPriv.h"

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "=================================================" << endl;
    cout << "   1. ТЕСТУВАННЯ ВИНЯТКІВ (3 способи передачі)   " << endl;
    cout << "=================================================" << endl;

    // 1. Стандартний виняток (Перехоплення за ПОСИЛАННЯМ)
    cout << "\n--- [Тест] Некоректний рядок (invalid_argument&) ---" << endl;
    try {
        FractionPub badStr("123abc45", 500);
    }
    catch (std::invalid_argument& e) {
        cout << "Зловлено: " << e.what() << endl;
    }

    // 2. Нащадок від стандартного (Перехоплення за ЗНАЧЕННЯМ)
    cout << "\n--- [Тест] Ділення на нуль (DivisionByZeroException) ---" << endl;
    try {
        FractionPub f1("15", 5000);
        FractionPub f2("0", 0);
        cout << "Спроба ділення: " << (f1 / f2) << endl;
    }
    catch (DivisionByZeroException e) {
        cout << "Зловлено: " << e.what() << endl;
    }

    // 3. Власний виняток (Перехоплення за ВКАЗІВНИКОМ)
    cout << "\n--- [Тест] Вихід за межі дробової частини (FracBoundsException*) ---" << endl;
    try {
        FractionPub f3("10", 99999); // Перевищує 9999
    }
    catch (FracBoundsException* e) {
        cout << "Зловлено: " << e->GetMessage() << endl;
        delete e; // Обов'язково звільняємо пам'ять!
    }

    cout << "\n=================================================" << endl;
    cout << "   2. ТЕСТУВАННЯ ПУБЛІЧНОГО УСПАДКОВУВАННЯ       " << endl;
    cout << "=================================================" << endl;

    try {
        FractionPub f1("15", 5000);
        FractionPub f2("2", 8000);

        cout << "Початкові значення:" << endl;
        cout << "f1 = " << f1 << endl;
        cout << "f2 = " << f2 << endl;

        cout << "\n--- Арифметичні операції ---" << endl;
        cout << "f1 + f2 = " << (f1 + f2) << endl;
        cout << "f1 - f2 = " << (f1 - f2) << endl;
        cout << "f1 * f2 = " << (f1 * f2) << endl;
        cout << "f1 / f2 = " << (f1 / f2) << endl;
        cout << "f1 % f2 = " << (f1 % f2) << endl;

        cout << "\n--- Операції порівняння ---" << endl;
        cout << "f1 == f2 : " << (f1 == f2 ? "True" : "False") << endl;
        cout << "f1 != f2 : " << (f1 != f2 ? "True" : "False") << endl;
        cout << "f1 > f2  : " << (f1 > f2 ? "True" : "False") << endl;
        cout << "f1 < f2  : " << (f1 < f2 ? "True" : "False") << endl;
        cout << "f1 >= f2 : " << (f1 >= f2 ? "True" : "False") << endl;
        cout << "f1 <= f2 : " << (f1 <= f2 ? "True" : "False") << endl;

        cout << "\n--- Інкремент та Декремент ---" << endl;
        cout << "Поточне f1: " << f1 << endl;
        cout << "Префіксний ++f1: " << ++f1 << endl;
        cout << "Постфіксний f1++: " << f1++ << " (зараз f1 стане " << f1 << ")" << endl;
        cout << "Префіксний --f1: " << --f1 << endl;
        cout << "Постфіксний f1--: " << f1-- << " (зараз f1 стане " << f1 << ")" << endl;

        cout << "\n--- Тестування потокового вводу (cin >>) ---" << endl;
        // Використовуємо stringstream для симуляції вводу з клавіатури, 
        // щоб програма автоматично пройшла тест без зупинки
        stringstream simulatedInput("42\n1234\n");
        FractionPub f3;
        cout << "Симулюємо ввід цілої частини '42' та дробової '1234'..." << endl;
        simulatedInput >> f3;
        cout << "Результат вводу f3: " << f3 << endl;

    }
    catch (...) {
        cout << "Невідома помилка під час тестування FractionPub!" << endl;
    }

    cout << "\n=================================================" << endl;
    cout << "   3. ТЕСТУВАННЯ ПРИВАТНОГО УСПАДКОВУВАННЯ       " << endl;
    cout << "=================================================" << endl;

    try {
        FractionPriv p1("10", 1000);
        FractionPriv p2("5", 9000);

        cout << "Початкові значення:" << endl;
        cout << "p1 = " << p1 << endl;
        cout << "p2 = " << p2 << endl;

        cout << "\n--- Робота з методами-обгортками (Wrapper methods) ---" << endl;
        cout << "Ціла частина p1 (через GetIntPart): " << p1.GetIntPart() << endl;
        cout << "Дробова частина p1 (через GetFracPart): " << p1.GetFracPart() << endl;
        p1.SetIntPart("99");
        p1.SetFracPart(5555);
        cout << "Змінили p1 (через SetIntPart та SetFracPart): " << p1 << endl;

        // Повертаємо назад для тестів
        p1.SetIntPart("10");
        p1.SetFracPart(1000);

        cout << "\n--- Арифметичні операції ---" << endl;
        cout << "p1 + p2 = " << (p1 + p2) << endl;
        cout << "p1 - p2 = " << (p1 - p2) << endl;
        cout << "p1 * p2 = " << (p1 * p2) << endl;
        cout << "p1 / p2 = " << (p1 / p2) << endl;
        cout << "p1 % p2 = " << (p1 % p2) << endl;

        cout << "\n--- Операції порівняння ---" << endl;
        cout << "p1 == p2 : " << (p1 == p2 ? "True" : "False") << endl;
        cout << "p1 > p2  : " << (p1 > p2 ? "True" : "False") << endl;

    }
    catch (...) {
        cout << "Невідома помилка під час тестування FractionPriv!" << endl;
    }

    cout << "\n=================================================" << endl;
    cout << "   ТЕСТУВАННЯ ЗАВЕРШЕНО УСПІШНО                  " << endl;
    cout << "=================================================" << endl;

    return 0;
}