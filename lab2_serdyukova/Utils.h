#pragma once
#include <iostream>
#include <string>
#include <cfloat>
#include <climits>

using namespace std;

// Объявления вспомогательных функций
template <typename T>
T GetCorrectNumber(T min, T max) {
    T x;
    while ((cin >> x).fail() || cin.peek() != '\n' || x < min || x > max) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\nДанные введены неверно" << endl;
        cout << "Повторите ввод: ";
    }
    return x;
}

void SetRussianLocale();

// Объявления глобальных переменных
extern int nextPipeId;
extern int nextCSId;