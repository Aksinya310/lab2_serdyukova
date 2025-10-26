#include "Pipe.h"
#include "Utils.h"
#include <iostream>
#include <string>
#include "Logger.h"

using namespace std;

void Add_pipe(vector<Pipe>& pipes) {
    Pipe p;
    cout << "Добавление трубы" << endl;
    p.id = nextPipeId++;

    cout << "Введите название: ";
    cin.clear();
    cin.ignore(INT_MAX, '\n');
    getline(cin, p.name1);
    cout << "Введите длину: ";
    p.length = GetCorrectNumber(0.0, DBL_MAX);
    cout << "Введите диаметр: ";
    p.diameter = GetCorrectNumber(0.0, DBL_MAX);
    p.sign = true;

    pipes.push_back(p);
    logger.log("Добавлена труба ID: " + to_string(p.id) + " Название: " + p.name1);
    cout << "Труба добавлена! ID: " << p.id << "\n" << endl;
}

void View_all_pipes(const vector<Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Нет добавленных труб" << endl;
        return;
    }

    cout << "=== Все трубы ===" << endl;
    for (const auto& pipe : pipes) {
        cout << "ID: " << pipe.id << endl;
        cout << "Название: " << pipe.name1 << endl;
        cout << "Длина: " << pipe.length << endl;
        cout << "Диаметр: " << pipe.diameter << endl;
        cout << "Признак 'в ремонте': " << (pipe.sign ? "не в ремонте" : "в ремонте") << endl;
        cout << "------------------------" << endl;
    }
}

void Edit_pipe(vector<Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Нет добавленных труб для редактирования" << endl;
        return;
    }

    View_all_pipes(pipes);
    cout << "Введите ID трубы для редактирования: ";
    int id_to_edit = GetCorrectNumber(1, nextPipeId - 1);

    for (auto& pipe : pipes) {
        if (pipe.id == id_to_edit) {
            string old_name = pipe.name1;
            bool old_sign = pipe.sign;
            cout << "Редактирование трубы ID: " << pipe.id << endl;
            cout << "Текущее название: " << pipe.name1 << endl;
            cout << "Введите новое название: ";
            cin.clear();
            cin.ignore(INT_MAX, '\n');
            getline(cin, pipe.name1);

            cout << "Текущая длина: " << pipe.length << endl;
            cout << "Введите новую длину: ";
            pipe.length = GetCorrectNumber(0.0, DBL_MAX);

            cout << "Текущий диаметр: " << pipe.diameter << endl;
            cout << "Введите новый диаметр: ";
            pipe.diameter = GetCorrectNumber(0.0, DBL_MAX);

            cout << "Текущий признак ремонта: " << (pipe.sign ? "не в ремонте" : "в ремонте") << endl;
            cout << "Введите новый признак (0 - в ремонте, 1 - не в ремонте): ";
            pipe.sign = GetCorrectNumber(0, 1);
            logger.log("Отредактирована труба ID: " + to_string(pipe.id));

            cout << "Труба успешно отредактирована!" << endl;
            return;
        }
    }
    cout << "Труба с ID " << id_to_edit << " не найдена!" << endl;
}

void Delete_pipe(vector<Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Нет добавленных труб для удаления" << endl;
        return;
    }

    View_all_pipes(pipes);
    cout << "Введите ID трубы для удаления: ";
    int id_to_delete = GetCorrectNumber(1, nextPipeId - 1);

    bool found = false;
    for (auto it = pipes.begin(); it != pipes.end(); ++it) {
        if (it->id == id_to_delete) {
            pipes.erase(it);
            logger.log("Удалена труба ID: " + to_string(id_to_delete));
            cout << "Труба с ID " << id_to_delete << " успешно удалена!" << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Труба с ID " << id_to_delete << " не найдена!" << endl;
    }
}

void Search_pipes(const vector<Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Нет труб для поиска" << endl;
        return;
    }

    cout << "=== Поиск труб ===" << endl;
    cout << "Выберите тип поиска:" << endl;
    cout << "1. По названию" << endl;
    cout << "2. По признаку 'в ремонте'" << endl;
    cout << "0. Назад" << endl;

    int choice = GetCorrectNumber(0, 2);

    vector<Pipe> found_pipes;

    switch (choice) {
    case 1: {
        // Поиск по названию
        string search_name;
        cout << "Введите название для поиска: ";
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        getline(cin, search_name);

        for (const auto& pipe : pipes) {
            if (pipe.name1.find(search_name) != string::npos) {
                found_pipes.push_back(pipe);
            }
        }
        break;
    }
    case 2: {
        // Поиск по признаку ремонта
        cout << "Искать трубы: " << endl;
        cout << "1. В ремонте" << endl;
        cout << "2. Не в ремонте" << endl;
        int repair_choice = GetCorrectNumber(1, 2);
        bool search_sign = (repair_choice == 1) ? false : true;

        for (const auto& pipe : pipes) {
            if (pipe.sign == search_sign) {
                found_pipes.push_back(pipe);
            }
        }
        break;
    }
    case 0:
        return;
    }

    // Показываем результаты поиска
    if (found_pipes.empty()) {
        cout << "Трубы по заданному фильтру не найдены" << endl;
    }
    else {
        cout << "=== Найдено " << found_pipes.size() << " труб ===" << endl;
        for (const auto& pipe : found_pipes) {
            cout << "ID: " << pipe.id << endl;
            cout << "Название: " << pipe.name1 << endl;
            cout << "Длина: " << pipe.length << endl;
            cout << "Диаметр: " << pipe.diameter << endl;
            cout << "Признак 'в ремонте': " << (pipe.sign ? "не в ремонте" : "в ремонте") << endl;
            cout << "------------------------" << endl;
        }
    }
}
void Batch_edit_pipes(vector<Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Нет труб для редактирования" << endl;
        return;
    }

    cout << "=== Пакетное редактирование труб ===" << endl;

    // Шаг 1: Выбор труб для редактирования
    vector<int> selected_ids;
    cout << "Выберите трубы для редактирования:" << endl;
    cout << "1. Все трубы" << endl;
    cout << "2. Только трубы в ремонте" << endl;
    cout << "3. Только трубы не в ремонте" << endl;
    cout << "4. Выбрать конкретные трубы по ID" << endl;

    int choice = GetCorrectNumber(1, 4);

    switch (choice) {
    case 1: // Все трубы
        for (const auto& pipe : pipes) {
            selected_ids.push_back(pipe.id);
        }
        break;

    case 2: // Только в ремонте
        for (const auto& pipe : pipes) {
            if (!pipe.sign) { // sign = false - в ремонте
                selected_ids.push_back(pipe.id);
            }
        }
        break;

    case 3: // Только не в ремонте
        for (const auto& pipe : pipes) {
            if (pipe.sign) { // sign = true - не в ремонте
                selected_ids.push_back(pipe.id);
            }
        }
        break;

    case 4: // Выбрать конкретные ID
        View_all_pipes(pipes);
        cout << "Введите ID труб через пробел (закончите 0): ";
        int id;
        while (cin >> id && id != 0) {
            selected_ids.push_back(id);
        }
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        break;
    }

    if (selected_ids.empty()) {
        cout << "Не выбрано ни одной трубы" << endl;
        return;
    }

    // Шаг 2: Выбор что редактировать
    cout << "\nЧто редактировать?" << endl;
    cout << "1. Признак 'в ремонте'" << endl;
    cout << "2. Название" << endl;
    cout << "3. И признак, и название" << endl;

    int edit_choice = GetCorrectNumber(1, 3);
    bool new_sign;
    string new_name;

    if (edit_choice == 1 || edit_choice == 3) {
        cout << "Установить признак 'в ремонте':" << endl;
        cout << "1. В ремонте" << endl;
        cout << "2. Не в ремонте" << endl;
        int sign_choice = GetCorrectNumber(1, 2);
        new_sign = (sign_choice == 2);
    }

    if (edit_choice == 2 || edit_choice == 3) {
        cout << "Введите новое название для всех выбранных труб: ";
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        getline(cin, new_name);
    }

    // Шаг 3: Применение изменений
    int edited_count = 0;
    for (auto& pipe : pipes) {
        // Проверяем, нужно ли редактировать эту трубу
        if (find(selected_ids.begin(), selected_ids.end(), pipe.id) != selected_ids.end()) {
            if (edit_choice == 1 || edit_choice == 3) {
                pipe.sign = new_sign;
            }
            if (edit_choice == 2 || edit_choice == 3) {
                pipe.name1 = new_name;
            }
            edited_count++;
        }
    }

    cout << "Успешно отредактировано " << edited_count << " труб" << endl;
}