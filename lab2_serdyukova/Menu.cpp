#include "Menu.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include "Logger.h"

using namespace std;

int menu() {
    int number;
    while (true) {
        cout << "Выберите пункт из меню" << endl;
        cout << "Меню:" << endl;
        cout << "1. Добавить трубу" << endl;
        cout << "2. Добавить КС" << endl;
        cout << "3. Просмотр всех объектов" << endl;
        cout << "4. Редактировать трубу" << endl;
        cout << "5. Редактировать КС" << endl;
        cout << "6. Удалить трубу" << endl;
        cout << "7. Удалить КС" << endl;
        cout << "8. Сохранить" << endl;
        cout << "9. Загрузить" << endl;
        cout << "10. Поиск труб" << endl;
        cout << "11. Поиск КС" << endl;
        cout << "12. Пакетное редактирование труб" << endl;  // НОВЫЙ ПУНКТ
        cout << "0. Выход" << endl;
        number = GetCorrectNumber(0, 12);  // Обновить до 12
        cout << "\n";
        break;
    }
    return number;
}

void View_all_objects(const vector<Pipe>& pipes, const vector<CS>& cs_list) {
    if (pipes.empty() && cs_list.empty()) {
        cout << "Нет добавленных объектов" << endl;
        return;
    }

    int choice;
    while (true) {
        cout << "Просмотр всех объектов:" << endl;
        cout << "1. Просмотреть все трубы" << endl;
        cout << "2. Просмотреть все КС" << endl;
        cout << "0. Назад" << endl;
        cout << "Выберите: ";
        choice = GetCorrectNumber(0, 2);

        switch (choice) {
        case 1:
            View_all_pipes(pipes);
            break;
        case 2:
            View_all_cs(cs_list);
            break;
        case 0:
            return;
        }
    }
}

void Save(const vector<Pipe>& pipes, const vector<CS>& cs_list) {
    if (pipes.empty() && cs_list.empty()) {
        cout << "Нет данных для сохранения" << endl;
        return;
    }

    string filename;
    cout << "Введите имя файла для сохранения: ";
    cin.ignore();
    getline(cin, filename);

    ofstream file(filename);
    if (file.is_open()) {
        // Сохраняем трубы
        file << "PIPES " << pipes.size() << endl;
        for (const auto& p : pipes) {
            file << p.id << " " << p.name1 << " " << p.length << " " << p.diameter << " " << p.sign << endl;
        }

        // Сохраняем КС
        file << "CS " << cs_list.size() << endl;
        for (const auto& c : cs_list) {
            file << c.id << " " << c.name2 << " " << c.number_workshop << " " << c.in_work << " " << c.effectiveness << endl;
        }

        file.close();
        cout << "Сохранено успешно!" << endl;
    }
    else {
        cout << "Ошибка сохранения!" << endl;
    }
}

void Load(vector<Pipe>& pipes, vector<CS>& cs_list, int& nextPipeId, int& nextCSId) {
    string filename;
    cout << "Введите имя файла для загрузки: ";
    cin.ignore();
    getline(cin, filename);

    ifstream file(filename);
    if (file.is_open()) {
        pipes.clear();
        cs_list.clear();

        string type;
        int count;

        // Загружаем трубы
        file >> type >> count;
        for (int i = 0; i < count; i++) {
            Pipe p;
            file >> p.id >> p.name1 >> p.length >> p.diameter >> p.sign;
            pipes.push_back(p);
            if (p.id >= nextPipeId) nextPipeId = p.id + 1;
        }

        // Загружаем КС
        file >> type >> count;
        for (int i = 0; i < count; i++) {
            CS c;
            file >> c.id >> c.name2 >> c.number_workshop >> c.in_work >> c.effectiveness;
            cs_list.push_back(c);
            if (c.id >= nextCSId) nextCSId = c.id + 1;
        }

        file.close();
        cout << "Загружено успешно!" << endl;
    }
    else {
        cout << "Ошибка загрузки!" << endl;
    }
}