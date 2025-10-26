#include <iostream>
#include <vector>
#include <locale>
#include <windows.h>
#include "menu.h"
#include "Utils.h"

using namespace std;

// Определяем глобальные переменные
int nextPipeId = 1;
int nextCSId = 1;

int main() {
    SetRussianLocale();
    vector<Pipe> pipes;
    vector<CS> cs_list;

    while (true) {
        int number = menu();
        switch (number) {
        case 1:
            Add_pipe(pipes);
            break;
        case 2:
            Add_cs(cs_list);
            break;
        case 3:
            View_all_objects(pipes, cs_list);
            break;
        case 4:
            Edit_pipe(pipes);
            break;
        case 5:
            Edit_cs(cs_list);
            break;
        case 6:
            Delete_pipe(pipes);
            break;
        case 7:
            Delete_cs(cs_list);
            break;
        case 8:
            Save(pipes, cs_list);
            break;
        case 9:
            Load(pipes, cs_list, nextPipeId, nextCSId);
            break;
        case 10:
            Search_pipes(pipes);
            break;
        case 11:
            Search_cs(cs_list);  // Теперь работает!
            break;
        case 12:
            Batch_edit_pipes(pipes);
            break;
        case 0:
            cout << "Пока!";
            cout << "\n";
            return 0;
        default:
            cout << "Неверный ввод";
            cout << "\n";
            break;
        }
    }
}