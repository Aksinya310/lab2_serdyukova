#include <iostream>
#include <locale>
#include <windows.h>
#include <limits>
#include "Network.h"
#include "Logger.h"

void setRussianLocale() {
    setlocale(LC_ALL, "RUS");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
}

int getMenuChoice() {
    int choice;
    while (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        std::cout << "Ошибка ввода! Пожалуйста, введите число от 0 до 15: ";
    }
    return choice;
}

int main() {
    setRussianLocale();
    Logger logger;
    Network network;

    while (true) {
        std::cout << "Газотранспортная сеть" << std::endl;
        std::cout << "1. Добавить трубу" << std::endl;
        std::cout << "2. Добавить КС" << std::endl;
        std::cout << "3. Просмотреть все объекты" << std::endl;
        std::cout << "4. Редактировать трубу" << std::endl;
        std::cout << "5. Редактировать КС" << std::endl;
        std::cout << "6. Пакетное редактирование труб" << std::endl;
        std::cout << "7. Поиск труб" << std::endl;
        std::cout << "8. Поиск КС" << std::endl;
        std::cout << "9. Удалить трубу" << std::endl;
        std::cout << "10. Удалить КС" << std::endl;
        std::cout << "11. Сохранить" << std::endl;
        std::cout << "12. Загрузить" << std::endl;
        std::cout << "13. Соединить КС трубой" << std::endl;
        std::cout << "14. Просмотреть соединения" << std::endl;
        std::cout << "15. Топологическая сортировка" << std::endl;
        std::cout << "16. Расчет максимального потока" << std::endl;
        std::cout << "17. Поиск кратчайшего пути" << std::endl;
        std::cout << "0. Выход" << std::endl;
        std::cout << "Выберите действие: ";


        int choice = getMenuChoice();

        switch (choice) {
        case 1:
            network.addPipe();
            logger.log("Добавлена труба");
            break;
        case 2:
            network.addCompressorStation();
            logger.log("Добавлена КС");
            break;
        case 3:
            network.displayAll();
            logger.log("Просмотр всех объектов");
            break;
        case 4:
            network.editPipe();
            logger.log("Редактирование трубы");
            break;
        case 5:
            network.editStation();
            logger.log("Редактирование КС");
            break;
        case 6:
            network.batchEditPipes();
            logger.log("Пакетное редактирование труб");
            break;
        case 7:
            network.searchPipes();
            logger.log("Поиск труб");
            break;
        case 8:
            network.searchStations();
            logger.log("Поиск КС");
            break;
        case 9:
            network.deletePipe();
            logger.log("Удаление трубы");
            break;
        case 10:
            network.deleteStation();
            logger.log("Удаление КС");
            break;
        case 11:
            network.saveToFile();
            logger.log("Сохранение данных");
            break;
        case 12:
            network.loadFromFile();
            logger.log("Загрузка данных");
            break;
        case 13:
            network.connectStations();
            logger.log("Соединение КС");
            break;
        case 14:
            network.displayConnections();
            logger.log("Просмотр соединений");
            break;
        case 15:
            network.performTopologicalSort();
            logger.log("Топологическая сортировка");
            break;
        case 16:
            network.calculateMaxFlow();
            logger.log("Расчет максимального потока");
            break;
        case 17:
            network.findShortestPath();
            logger.log("Поиск кратчайшего пути");
            break;
        case 0:
            std::cout << "Выход из программы" << std::endl;
            return 0;
        default:
            std::cout << "Неверный выбор! Пожалуйста, выберите действие от 0 до 17" << std::endl;
            break;
        }
        std::cout << std::endl;
    }

    return 0;
}