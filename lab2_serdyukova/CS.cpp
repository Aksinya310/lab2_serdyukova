#include "CS.h"
#include "Utils.h"
#include <iostream>
#include <string>
#include "Logger.h"

using namespace std;

void Add_cs(vector<CS>& cs_list) {
    CS c;
    cout << "Добавление КС" << endl;
    c.id = nextCSId++;

    cout << "Введите название: ";
    cin.clear();
    cin.ignore(INT_MAX, '\n');
    getline(cin, c.name2);
    cout << "Введите количество цехов: ";
    c.number_workshop = GetCorrectNumber(0, INT_MAX);
    cout << "Введите количество цехов в работе: ";
    c.in_work = GetCorrectNumber(0, c.number_workshop);
    cout << "Введите эффективность (от 0 до 1): ";
    c.effectiveness = GetCorrectNumber(0.0, 1.0);

    cs_list.push_back(c);
    logger.log("Добавлена КС ID: " + to_string(c.id) + " Название: " + c.name2);
    cout << "КС добавлена! ID: " << c.id << "\n" << endl;
}

void View_all_cs(const vector<CS>& cs_list) {
    if (cs_list.empty()) {
        cout << "Нет добавленных КС" << endl;
        return;
    }

    cout << "=== Все КС ===" << endl;
    for (const auto& cs : cs_list) {
        cout << "ID: " << cs.id << endl;
        cout << "Название: " << cs.name2 << endl;
        cout << "Количество цехов: " << cs.number_workshop << endl;
        cout << "Количество цехов в работе: " << cs.in_work << endl;
        cout << "Эффективность: " << cs.effectiveness << endl;
        cout << "------------------------" << endl;
    }
}

void Edit_cs(vector<CS>& cs_list) {
    if (cs_list.empty()) {
        cout << "Нет добавленных КС для редактирования" << endl;
        return;
    }

    View_all_cs(cs_list);
    cout << "Введите ID КС для редактирования: ";
    int id_to_edit = GetCorrectNumber(1, nextCSId - 1);

    for (auto& cs : cs_list) {
        if (cs.id == id_to_edit) {
            cout << "Редактирование КС ID: " << cs.id << endl;
            cout << "Текущее название: " << cs.name2 << endl;
            cout << "Введите новое название: ";
            cin.clear();
            cin.ignore(INT_MAX, '\n');
            getline(cin, cs.name2);

            cout << "Текущее количество цехов: " << cs.number_workshop << endl;
            cout << "Введите новое количество цехов: ";
            cs.number_workshop = GetCorrectNumber(0, INT_MAX);

            cout << "Текущее количество цехов в работе: " << cs.in_work << endl;
            cout << "Введите новое количество (не более " << cs.number_workshop << "): ";
            cs.in_work = GetCorrectNumber(0, cs.number_workshop);

            cout << "Текущая эффективность: " << cs.effectiveness << endl;
            cout << "Введите новую эффективность (0-1): ";
            cs.effectiveness = GetCorrectNumber(0.0, 1.0);

            cout << "КС успешно отредактирована!" << endl;
            return;
        }
    }
    cout << "КС с ID " << id_to_edit << " не найдена!" << endl;
}

void Delete_cs(vector<CS>& cs_list) {
    if (cs_list.empty()) {
        cout << "Нет добавленных КС для удаления" << endl;
        return;
    }

    View_all_cs(cs_list);
    cout << "Введите ID КС для удаления: ";
    int id_to_delete = GetCorrectNumber(1, nextCSId - 1);

    bool found = false;
    for (auto it = cs_list.begin(); it != cs_list.end(); ++it) {
        if (it->id == id_to_delete) {
            cs_list.erase(it);
            logger.log("Удалена КС ID: " + to_string(id_to_delete));
            cout << "КС с ID " << id_to_delete << " успешно удалена!" << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "КС с ID " << id_to_delete << " не найдена!" << endl;
    }
}
void Search_cs(const vector<CS>& cs_list) {
    if (cs_list.empty()) {
        cout << "Нет КС для поиска" << endl;
        return;
    }

    cout << "=== Поиск КС ===" << endl;
    cout << "Выберите тип поиска:" << endl;
    cout << "1. По названию" << endl;
    cout << "2. По проценту незадействованных цехов" << endl;
    cout << "0. Назад" << endl;

    int choice = GetCorrectNumber(0, 2);

    vector<CS> found_cs;

    switch (choice) {
    case 1: {
        // Поиск по названию
        string search_name;
        cout << "Введите название для поиска: ";
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        getline(cin, search_name);

        for (const auto& cs : cs_list) {
            if (cs.name2.find(search_name) != string::npos) {
                found_cs.push_back(cs);
            }
        }
        break;
    }
    case 2: {
        // Поиск по проценту незадействованных цехов
        cout << "Введите максимальный процент незадействованных цехов (0-100): ";
        double max_percent = GetCorrectNumber(0.0, 100.0);

        for (const auto& cs : cs_list) {
            double unused_percent = 0.0;
            if (cs.number_workshop > 0) {
                unused_percent = ((cs.number_workshop - cs.in_work) * 100.0) / cs.number_workshop;
            }

            if (unused_percent <= max_percent) {
                found_cs.push_back(cs);
            }
        }
        break;
    }
    case 0:
        return;
    }

    // Показываем результаты поиска
    if (found_cs.empty()) {
        cout << "КС по заданному фильтру не найдены" << endl;
    }
    else {
        cout << "=== Найдено " << found_cs.size() << " КС ===" << endl;
        for (const auto& cs : found_cs) {
            double unused_percent = 0.0;
            if (cs.number_workshop > 0) {
                unused_percent = ((cs.number_workshop - cs.in_work) * 100.0) / cs.number_workshop;
            }

            cout << "ID: " << cs.id << endl;
            cout << "Название: " << cs.name2 << endl;
            cout << "Цехов всего: " << cs.number_workshop << endl;
            cout << "Цехов в работе: " << cs.in_work << endl;
            cout << "Незадействовано: " << unused_percent << "%" << endl;
            cout << "Эффективность: " << cs.effectiveness << endl;
            cout << "------------------------" << endl;
        }
    }
}