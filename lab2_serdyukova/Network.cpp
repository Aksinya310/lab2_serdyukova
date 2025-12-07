#include "Network.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <sstream>
#include <cmath>


template<typename T>
T Network::getCorrectNumber(T min, T max) {
    T x;
    while (!(std::cin >> x) || x < min || x > max) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка ввода. Повторите: ";
    }
    return x;
}
void Network::clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void Network::addPipe() {
    std::string name;
    double length, diameter;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Добавление трубы:" << std::endl;
    std::cout << "Введите название: ";
    std::getline(std::cin, name);
    std::cout << "Введите длину: ";
    length = getCorrectNumber(0.0, std::numeric_limits<double>::max());
    std::cout << "Введите диаметр: ";
    diameter = getCorrectNumber(0.0, std::numeric_limits<double>::max());

    Pipe newPipe(name, length, diameter);
    pipes[newPipe.getId()] = newPipe;
    std::cout << "Труба добавлена с ID: " << newPipe.getId() << std::endl;
}

void Network::addCompressorStation() {
    std::string name;
    int workshopCount, workingWorkshops;
    double efficiency;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Добавление КС:" << std::endl;
    std::cout << "Введите название: ";
    std::getline(std::cin, name);
    std::cout << "Введите количество цехов: ";
    workshopCount = getCorrectNumber(1, std::numeric_limits<int>::max());
    std::cout << "Введите количество работающих цехов: ";
    workingWorkshops = getCorrectNumber(0, workshopCount);
    std::cout << "Введите эффективность (0-1): ";
    efficiency = getCorrectNumber(0.0, 1.0);

    CompressorStation newStation(name, workshopCount, workingWorkshops, efficiency);
    stations[newStation.getId()] = newStation;
    std::cout << "КС добавлена с ID: " << newStation.getId() << std::endl;
}

void Network::displayAll() const {
    std::cout << "=== ТРУБЫ ===" << std::endl;
    if (pipes.empty()) {
        std::cout << "Трубы отсутствуют" << std::endl;
    }
    else {
        for (const auto& pair : pipes) {
            pair.second.display();
            std::cout << std::endl;
        }
    }

    std::cout << "=== КОМПРЕССОРНЫЕ СТАНЦИИ ===" << std::endl;
    if (stations.empty()) {
        std::cout << "КС отсутствуют" << std::endl;
    }
    else {
        for (const auto& pair : stations) {
            pair.second.display();
            std::cout << std::endl;
        }
    }
}

void Network::displayPipes() const {
    if (pipes.empty()) {
        std::cout << "Трубы отсутствуют" << std::endl;
        return;
    }
    for (const auto& pair : pipes) {
        pair.second.display();
        std::cout << std::endl;
    }
}

void Network::displayStations() const {
    if (stations.empty()) {
        std::cout << "КС отсутствуют" << std::endl;
        return;
    }
    for (const auto& pair : stations) {
        pair.second.display();
        std::cout << std::endl;
    }
}

void Network::editPipe() {
    if (pipes.empty()) {
        std::cout << "Нет труб для редактирования" << std::endl;
        return;
    }

    std::cout << "Введите ID трубы для редактирования: ";
    int id = getCorrectNumber(1, std::numeric_limits<int>::max());

    auto it = pipes.find(id);
    if (it != pipes.end()) {
        it->second.edit();
        std::cout << "Труба отредактирована" << std::endl;
    }
    else {
        std::cout << "Труба с ID " << id << " не найдена" << std::endl;
    }
}

void Network::editStation() {
    if (stations.empty()) {
        std::cout << "Нет КС для редактирования" << std::endl;
        return;
    }

    std::cout << "Введите ID КС для редактирования: ";
    int id = getCorrectNumber(1, std::numeric_limits<int>::max());

    auto it = stations.find(id);
    if (it != stations.end()) {
        it->second.edit();
        std::cout << "КС отредактирована" << std::endl;
    }
    else {
        std::cout << "КС с ID " << id << " не найдена" << std::endl;
    }
}

std::vector<int> Network::findPipesByName(const std::string& name) {
    std::vector<int> result;
    for (const auto& pair : pipes) {
        if (pair.second.getName().find(name) != std::string::npos) {
            result.push_back(pair.first);
        }
    }
    return result;
}

std::vector<int> Network::findPipesByRepairStatus(bool underRepair) {
    std::vector<int> result;
    for (const auto& pair : pipes) {
        if (pair.second.isUnderRepair() == underRepair) {
            result.push_back(pair.first);
        }
    }
    return result;
}

std::vector<int> Network::findStationsByName(const std::string& name) {
    std::vector<int> result;
    for (const auto& pair : stations) {
        if (pair.second.getName().find(name) != std::string::npos) {
            result.push_back(pair.first);
        }
    }
    return result;
}

std::vector<int> Network::findStationsByUnusedPercentage(double minPercentage, double maxPercentage) {
    std::vector<int> result;
    for (const auto& pair : stations) {
        double percentage = pair.second.getUnusedPercentage();
        if (percentage >= minPercentage && percentage <= maxPercentage) {
            result.push_back(pair.first);
        }
    }
    return result;
}

void Network::searchPipes() {
    std::cout << "Поиск труб:" << std::endl;
    std::cout << "1. По названию" << std::endl;
    std::cout << "2. По статусу ремонта" << std::endl;
    std::cout << "Выберите критерий: ";

    int choice = getCorrectNumber(1, 2);
    std::vector<int> foundIds;

    if (choice == 1) {
        std::string name;
        std::cout << "Введите название для поиска: ";
        clearInput();
        std::getline(std::cin, name);
        foundIds = findPipesByName(name);
    }
    else {
        std::cout << "Введите статус ремонта (0 - не в ремонте, 1 - в ремонте): ";
        bool status = getCorrectNumber(0, 1);
        foundIds = findPipesByRepairStatus(status);
    }

    if (foundIds.empty()) {
        std::cout << "Трубы не найдены" << std::endl;
    }
    else {
        std::cout << "Найдено труб: " << foundIds.size() << std::endl;
        for (int id : foundIds) {
            pipes.at(id).display();
            std::cout << std::endl;
        }
    }
}

void Network::searchStations() {
    std::cout << "Поиск КС:" << std::endl;
    std::cout << "1. По названию" << std::endl;
    std::cout << "2. По проценту незадействованных цехов" << std::endl;
    std::cout << "Выберите критерий: ";

    int choice = getCorrectNumber(1, 2);
    std::vector<int> foundIds;

    if (choice == 1) {
        std::string name;
        std::cout << "Введите название для поиска: ";
        clearInput();
        std::getline(std::cin, name);
        foundIds = findStationsByName(name);
    }
    else {
        std::cout << "Введите минимальный процент: ";
        double minPerc = getCorrectNumber(0.0, 100.0);
        std::cout << "Введите максимальный процент: ";
        double maxPerc = getCorrectNumber(minPerc, 100.0);
        foundIds = findStationsByUnusedPercentage(minPerc, maxPerc);
    }

    if (foundIds.empty()) {
        std::cout << "КС не найдены" << std::endl;
    }
    else {
        std::cout << "Найдено КС: " << foundIds.size() << std::endl;
        for (int id : foundIds) {
            stations.at(id).display();
            std::cout << std::endl;
        }
    }
}

void Network::batchEditPipes() {
    std::vector<int> foundIds;

    std::cout << "Пакетное редактирование труб:" << std::endl;
    std::cout << "1. Выбрать все трубы" << std::endl;
    std::cout << "2. Найти трубы по критериям" << std::endl;
    std::cout << "Выберите вариант: ";

    int choice = getCorrectNumber(1, 2);

    if (choice == 1) {
        for (const auto& pair : pipes) {
            foundIds.push_back(pair.first);
        }
    }
    else {
        std::cout << "Поиск труб:" << std::endl;
        std::cout << "1. По названию" << std::endl;
        std::cout << "2. По статусу ремонта" << std::endl;
        std::cout << "Выберите критерий: ";

        int searchChoice = getCorrectNumber(1, 2);

        if (searchChoice == 1) {
            std::string name;
            std::cout << "Введите название для поиска: ";
            clearInput();
            std::getline(std::cin, name);
            foundIds = findPipesByName(name);
        }
        else {
            std::cout << "Введите статус ремонта (0 - не в ремонте, 1 - в ремонте): ";
            bool status = getCorrectNumber(0, 1);
            foundIds = findPipesByRepairStatus(status);
        }

        if (foundIds.empty()) {
            std::cout << "Трубы не найдены" << std::endl;
            return;
        }

        std::cout << "Найдено труб: " << foundIds.size() << std::endl;
        for (int id : foundIds) {
            pipes.at(id).display();
            std::cout << std::endl;
        }

        std::cout << "1. Редактировать все найденные трубы" << std::endl;
        std::cout << "2. Выбрать конкретные трубы по ID" << std::endl;
        std::cout << "Выберите вариант: ";

        int editChoice = getCorrectNumber(1, 2);

        if (editChoice == 2) {
            std::vector<int> selectedIds;
            std::cout << "Введите ID труб через пробел: ";
            clearInput();
            std::string line;
            std::getline(std::cin, line);

            std::stringstream ss(line);
            int id;
            while (ss >> id) {
                if (std::find(foundIds.begin(), foundIds.end(), id) != foundIds.end()) {
                    selectedIds.push_back(id);
                }
            }
            foundIds = selectedIds;
        }
    }

    if (foundIds.empty()) {
        std::cout << "Нет труб для редактирования" << std::endl;
        return;
    }

    std::cout << "Выберите действие:" << std::endl;
    std::cout << "1. Изменить статус ремонта" << std::endl;
    std::cout << "2. Удалить выбранные трубы" << std::endl;
    std::cout << "Выберите действие: ";

    int action = getCorrectNumber(1, 2);

    if (action == 1) {
        std::cout << "Введите новый статус ремонта (0 - не в ремонте, 1 - в ремонте): ";
        bool newStatus = getCorrectNumber(0, 1);

        for (int id : foundIds) {
            pipes.at(id).setUnderRepair(newStatus);
        }
        std::cout << "Статус ремонта обновлен для " << foundIds.size() << " труб" << std::endl;
    }
    else {
        for (int id : foundIds) {
            pipes.erase(id);
        }
        std::cout << "Удалено " << foundIds.size() << " труб" << std::endl;
    }
}

void Network::deletePipe() {
    if (pipes.empty()) {
        std::cout << "Нет труб для удаления" << std::endl;
        return;
    }

    std::cout << "Введите ID трубы для удаления: ";
    int id = getCorrectNumber(1, std::numeric_limits<int>::max());

    if (pipes.erase(id)) {
        
        graph.removeConnectionsWithPipe(id);  
        std::cout << "Труба и все соединения с ней удалены" << std::endl;
    }
    else {
        std::cout << "Труба с ID " << id << " не найдена" << std::endl;
    }
}

void Network::deleteStation() {
    if (stations.empty()) {
        std::cout << "Нет КС для удаления" << std::endl;
        return;
    }

    std::cout << "Введите ID КС для удаления: ";
    int id = getCorrectNumber(1, std::numeric_limits<int>::max());

    if (stations.erase(id)) {
        graph.removeConnectionsWithStation(id);  
        std::cout << "КС и все соединения с ней удалены" << std::endl;
    }
    else {
        std::cout << "КС с ID " << id << " не найдена" << std::endl;
    }
}

void Network::saveToFile() {
    std::string filename;
    std::cout << "Введите имя файла для сохранения: ";
    clearInput();
    std::getline(std::cin, filename);

    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Ошибка открытия файла" << std::endl;
        return;
    }

    // Сохраняем трубы
    file << pipes.size() << std::endl;
    for (const auto& pair : pipes) {
        const Pipe& pipe = pair.second;
        file << pipe.getId() << std::endl;
        file << pipe.getName() << std::endl;
        file << pipe.getLength() << std::endl;
        file << pipe.getDiameter() << std::endl;
        file << pipe.isUnderRepair() << std::endl;
    }

    // Сохраняем КС
    file << stations.size() << std::endl;
    for (const auto& pair : stations) {
        const CompressorStation& station = pair.second;
        file << station.getId() << std::endl;
        file << station.getName() << std::endl;
        file << station.getWorkshopCount() << std::endl;
        file << station.getWorkingWorkshops() << std::endl;
        file << station.getEfficiency() << std::endl;
    }

    const auto& connections = graph.getAdjacencyList();
    file << connections.size() << std::endl;
    for (const auto& pair : connections) {
        file << pair.first << std::endl;
        file << pair.second.size() << std::endl;
        for (const auto& conn : pair.second) {
            file << conn.targetStationId << std::endl;
            file << conn.pipeId << std::endl;
            file << conn.diameter << std::endl;
            file << conn.capacity << std::endl;   
            file << conn.weight << std::endl;     
        }
    }

    file.close();
    std::cout << "Данные сохранены в файл: " << filename << std::endl;
}

void Network::loadFromFile() {
    std::string filename;
    std::cout << "Введите имя файла для загрузки: ";
    clearInput();
    std::getline(std::cin, filename);

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Ошибка открытия файла" << std::endl;
        return;
    }

    pipes.clear();
    stations.clear();
    Graph newGraph; 

    
    int pipeCount;
    file >> pipeCount;
    file.ignore();

    for (int i = 0; i < pipeCount; ++i) {
        int id;
        std::string name;
        double length, diameter;
        bool underRepair;

        file >> id;
        file.ignore();
        std::getline(file, name);
        file >> length >> diameter >> underRepair;
        file.ignore();

        Pipe pipe(name, length, diameter);
        pipe.setUnderRepair(underRepair);
        pipes[id] = pipe;
    }

    
    int stationCount;
    file >> stationCount;
    file.ignore();

    for (int i = 0; i < stationCount; ++i) {
        int id;
        std::string name;
        int workshopCount, workingWorkshops;
        double efficiency;

        file >> id;
        file.ignore();
        std::getline(file, name);
        file >> workshopCount >> workingWorkshops >> efficiency;
        file.ignore();

        CompressorStation station(name, workshopCount, workingWorkshops, efficiency);
        stations[id] = station;
    }

    int connectionCount;
    file >> connectionCount;
    file.ignore();

    for (int i = 0; i < connectionCount; ++i) {
        int sourceId;
        file >> sourceId;
        file.ignore();

        int connCount;
        file >> connCount;
        file.ignore();

        for (int j = 0; j < connCount; ++j) {
            int targetId, pipeId;
            double diameter, cap, w;

            file >> targetId;
            file.ignore();
            file >> pipeId;
            file.ignore();
            file >> diameter;
            file.ignore();
            file >> cap;    
            file.ignore();
            file >> w;      
            file.ignore();

            newGraph.addConnection(sourceId, targetId, pipeId,
                diameter, cap, w);
        }
    }

    graph = newGraph;
    file.close();
    std::cout << "Данные загружены из файла: " << filename << std::endl;
}

void Network::connectStations() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (stations.size() < 2) {
        std::cout << "Для соединения необходимо как минимум 2 КС" << std::endl;
        return;
    }

    if (pipes.empty()) {
        std::cout << "Нет доступных труб для соединения" << std::endl;
        return;
    }

    std::cout << "Соединение КС трубой:" << std::endl;

    std::cout << "Доступные КС:" << std::endl;
    for (const auto& pair : stations) {
        std::cout << "ID: " << pair.first << " - " << pair.second.getName() << std::endl;
    }

    std::cout << "Введите ID КС входа: ";
    int sourceId = getCorrectNumber(1, std::numeric_limits<int>::max());
    if (stations.find(sourceId) == stations.end()) {
        std::cout << "КС с ID " << sourceId << " не найдена" << std::endl;
        return;
    }

    std::cout << "Введите ID КС выхода: ";
    int targetId = getCorrectNumber(1, std::numeric_limits<int>::max());
    if (stations.find(targetId) == stations.end()) {
        std::cout << "КС с ID " << targetId << " не найдена" << std::endl;
        return;
    }

    if (sourceId == targetId) {
        std::cout << "Нельзя соединить КС саму с собой" << std::endl;
        return;
    }

    std::cout << "Введите диаметр трубы (530, 720, 1020, 1220, 1420): ";
    double diameter = getCorrectNumber(0.0, std::numeric_limits<double>::max());

    std::vector<double> allowedDiameters = { 530, 720, 1020, 1220, 1420 };
    bool validDiameter = false;
    for (double d : allowedDiameters) {
        if (std::abs(diameter - d) < 0.001) {
            validDiameter = true;
            break;
        }
    }

    if (!validDiameter) {
        std::cout << "Недопустимый диаметр. Используйте: 530, 720, 1020, 1220 или 1420 мм" << std::endl;
        return;
    }

    std::vector<int> availablePipes = findAvailablePipesByDiameter(diameter);

    if (availablePipes.empty()) {
        std::cout << "Нет доступных труб диаметром " << diameter << " мм" << std::endl;
        std::cout << "Хотите создать новую трубу? (1 - да, 0 - нет): ";
        int choice = getCorrectNumber(0, 1);

        if (choice == 1) {
            addPipe();
            availablePipes = findAvailablePipesByDiameter(diameter);
        }
        else {
            return;
        }
    }

    if (!availablePipes.empty()) {
        int selectedPipeId = availablePipes[0];
        Pipe& selectedPipe = pipes[selectedPipeId];

        if (graph.wouldCreateCycle(sourceId, targetId)) {
            std::cout << "Ошибка: соединение создаст цикл в газопроводе!" << std::endl;
            return;
        }

        double capacity = getProductivityByDiameter(diameter);
        double weight = selectedPipe.getLength(); 

        graph.addConnection(sourceId, targetId, selectedPipeId,
            diameter, capacity, weight);
        graph.markPipeAsUsed(selectedPipeId);

        std::cout << "КС " << sourceId << " соединена с КС " << targetId
            << " трубой ID: " << selectedPipeId
            << " (диаметр: " << diameter << " мм, "
            << "производительность: " << capacity << " млн.м?/сут)" << std::endl;
    }
    else {
        std::cout << "Не удалось найти подходящую трубу" << std::endl;
    }
}  

void Network::displayConnections() const {
    graph.displayConnections();
}

void Network::performTopologicalSort() const {
    if (stations.empty()) {
        std::cout << "Нет КС для сортировки" << std::endl;
        return;
    }

    std::vector<int> sortedStations = graph.topologicalSort(stations);

    std::cout << "=== ТОПОЛОГИЧЕСКАЯ СОРТИРОВКА ===" << std::endl;
    std::cout << "Порядок обработки КС:" << std::endl;

    for (size_t i = 0; i < sortedStations.size(); ++i) {
        int stationId = sortedStations[i];
        if (stations.find(stationId) != stations.end()) {
            std::cout << i + 1 << ". КС ID: " << stationId
                << " - " << stations.at(stationId).getName() << std::endl;
        }
    }
}

std::vector<int> Network::findAvailablePipesByDiameter(double diameter) const {
    std::vector<int> availablePipes;

    for (const auto& pair : pipes) {
        const Pipe& pipe = pair.second;
        if (std::abs(pipe.getDiameter() - diameter) < 0.001 &&
            !graph.isPipeUsed(pipe.getId()) &&
            !pipe.isUnderRepair()) {
            availablePipes.push_back(pipe.getId());
        }
    }

    return availablePipes;
}

double Network::getProductivityByDiameter(double diameter) const {
    auto it = Constants::PIPE_PRODUCTIVITY.find(diameter);
    if (it != Constants::PIPE_PRODUCTIVITY.end()) {
        return it->second;
    }
    return 0.0;
}

void Network::calculateMaxFlow() {
    if (stations.size() < 2) {
        std::cout << "Для расчета потока необходимо как минимум 2 КС" << std::endl;
        return;
    }

    std::cout << "=== РАСЧЕТ МАКСИМАЛЬНОГО ПОТОКА ===" << std::endl;

    std::cout << "Доступные КС:" << std::endl;
    for (const auto& pair : stations) {
        std::cout << "ID: " << pair.first << " - " << pair.second.getName() << std::endl;
    }

    std::cout << "Введите ID КС-источника: ";
    int sourceId = getCorrectNumber(1, std::numeric_limits<int>::max());
    if (stations.find(sourceId) == stations.end()) {
        std::cout << "КС с ID " << sourceId << " не найдена" << std::endl;
        return;
    }

    std::cout << "Введите ID КС-стока: ";
    int sinkId = getCorrectNumber(1, std::numeric_limits<int>::max());
    if (stations.find(sinkId) == stations.end()) {
        std::cout << "КС с ID " << sinkId << " не найдена" << std::endl;
        return;
    }

    if (sourceId == sinkId) {
        std::cout << "Источник и сток не могут быть одинаковыми" << std::endl;
        return;
    }

    double maxFlow = graph.calculateMaxFlow(sourceId, sinkId, pipes);

    std::cout << "Максимальный поток от КС " << sourceId
        << " к КС " << sinkId << ": "
        << maxFlow << " млн. м?/сут" << std::endl;
}

void Network::findShortestPath() {
    if (stations.size() < 2) {
        std::cout << "Для поиска пути необходимо как минимум 2 КС" << std::endl;
        return;
    }

    std::cout << "=== ПОИСК КРАТЧАЙШЕГО ПУТИ ===" << std::endl;

    std::cout << "Доступные КС:" << std::endl;
    for (const auto& pair : stations) {
        std::cout << "ID: " << pair.first << " - " << pair.second.getName() << std::endl;
    }

    std::cout << "Введите ID начальной КС: ";
    int startId = getCorrectNumber(1, std::numeric_limits<int>::max());
    if (stations.find(startId) == stations.end()) {
        std::cout << "КС с ID " << startId << " не найдена" << std::endl;
        return;
    }

    std::cout << "Введите ID конечной КС: ";
    int endId = getCorrectNumber(1, std::numeric_limits<int>::max());
    if (stations.find(endId) == stations.end()) {
        std::cout << "КС с ID " << endId << " не найдена" << std::endl;
        return;
    }

    if (startId == endId) {
        std::cout << "Начальная и конечная КС не могут быть одинаковыми" << std::endl;
        return;
    }

    std::vector<int> path = graph.findShortestPath(startId, endId, pipes);

    if (path.empty()) {
        std::cout << "Путь от КС " << startId << " к КС " << endId << " не найден" << std::endl;
    }
    else {
        std::cout << "Кратчайший путь: ";
        for (size_t i = 0; i < path.size(); ++i) {
            std::cout << "КС " << path[i];
            if (i < path.size() - 1) {
                std::cout << " -> ";
            }
        }
        std::cout << std::endl;

        double pathLength = graph.getPathLength(path, pipes);
        if (pathLength >= Constants::INFINITY_WEIGHT) {
            std::cout << "Внимание! На пути есть трубы в ремонте!" << std::endl;
        }
        else {
            std::cout << "Общая длина пути: " << pathLength << " км" << std::endl;
        }
    }
}
