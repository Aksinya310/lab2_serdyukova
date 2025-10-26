#include "Utils.h"
#include <iostream>
#include <locale>
#include <windows.h>

using namespace std;

void SetRussianLocale() {
    setlocale(LC_ALL, "RUS");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
}