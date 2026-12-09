#include <iostream>
#include <format>
#include <vector>
#include <queue>
#include <algorithm>
#include <limits>
#include "GTS.h"
#include "Utils.h"

using namespace std;

void GTS::addPipe()
{
	inputObjects(pipes, maxPipeID++);
}

void GTS::addStation()
{
	inputObjects(css, maxStationID++);
}

void GTS::showAll() const
{
	if (pipes.empty() && css.empty()) {
		cout << "Предупреждение: Труба и КС не созданы" << endl;
		return;
	}
	outputObjects(pipes, "Вывод данных для трубы:");
	outputObjects(css, "Вывод данных для станции:");
	outputConnections(connections);
}

void GTS::editPipes(const std::vector<int>& result)
{
	for (const auto& i : result) {
		pipes[i].editUnderRepair();
	}
}

void GTS::editStations(const std::vector<int>& result)
{
	double workshopPercentage = 0;
	readValidNumber(std::cin, workshopPercentage, "Введите процент рабочих цехов от общего кол-ва цехов: ", 0.0, 100.0);
	for (const auto& i : result) {
		css[i].editTotalWorkingShops(workshopPercentage);
	}
}

void GTS::saveToFile() const
{
	if (pipes.empty() && css.empty()) {
		cout << "Предупреждение: Труба и КС не созданы" << endl;
		return;
	}
	string file_name;
	cout << "Укажите название файла: ";
	getline(cin, file_name);
	savedDataToFile(file_name, pipes, css, connections);
}

void GTS::loadFromFile()
{
	string file_name;
	cout << "Укажите название файла: ";
	getline(cin, file_name);
	loadDataFromFile(file_name, pipes, css, connections, maxPipeID, maxStationID);
}

bool GTS::isPipeConnected(int id) const
{
	for (const auto& [key, value] : connections) {
		if (id == key) {
			return true;
		}
	}
	return false;
}

bool GTS::isStationConnected(int id) const
{
	for (const auto& [key, value] : connections) {
		if (id == value.first || id == value.second) {
			return true;
		}
	}
	return false;
}

void GTS::deletePipes(const std::vector<int>& result)
{
	for (const auto& id : result) {
		if (isPipeConnected(id)) {
			cout << "\nПредупреждение: Труба с ID " << id << " подключена к газотранспортной сети" << endl;
			int choice;
			readValidNumber(std::cin, choice, "Удалить трубу с ID и соответствующее соединение? (1 - да, 0 - нет) : ", 0, 1);
			if (choice == 1) {
				connections.erase(id);
				pipes.erase(id);
				cout << "Труба с ID " << id << " и соответствующее соединение удалены" << endl;
			}
			else {
				continue;
			}
		}
		else {
			pipes.erase(id);
			cout << "Труба с ID " << id << " удалена" << endl;
		}
	}
}

void GTS::deleteStations(const std::vector<int>& result)
{
	for (const auto& id : result) {
		if (isStationConnected(id)) {
			int choice;
			cout << "\nПредупреждение: Станция с ID " << id << " подключена к газотранспортной сети" << endl;
			readValidNumber(std::cin, choice, "Удалить станцию с ID и соответствующее соединение? (1 - да, 0 - нет) : ", 0, 1);
			if (choice == 1) {
				vector<int> toErase = {};
				for (const auto& [key, value] : connections) {
					if (value.first == id || value.second == id) {
						toErase.push_back(key);
					}
				}
				for (const auto& pipeID : toErase) {
					connections.erase(pipeID);
				}
				css.erase(id);
				cout << "Станция с ID " << id << " и соответствующее соединение удалены" << endl;
			}
			else {
				continue;
			}
		}
		else {
			css.erase(id);
			cout << "Станция с ID " << id << " удалена" << endl;
		}
	}
}

int GTS::findFreePipeByDiameter(int diameter) const
{
	for (const auto& [key, item] : pipes) {
		if (!isPipeConnected(key) && item.getDiameter() == diameter && !item.getUnderRepair()) {
			return key;
		}
	}
	return 0;
}

int GTS::inputStationId(const std::string& prompt, int excludeID) const
{
	int csID;
	while (true) {
		readValidNumber(std::cin, csID, prompt, 1);
		if (css.count(csID) == 0) {
			cout << "Станции с таким ID не существует" << endl;
		}
		else if (csID == excludeID) {
			cout << "Нельзя соединить станцию саму с собой" << endl;
		}
		else {
			break;
		}
	}
	return csID;
}

int GTS::findOrCreatePipe(int diameter)
{
	int pipeID = findFreePipeByDiameter(diameter);
	if (pipeID == 0) {
		cout << "Нет свободной трубы с таким диаметром, добавим новую:" << endl;
		Pipe newPipe;
		newPipe.setID(maxPipeID++);
		newPipe.inputForConnection(diameter);
		pipes.emplace(newPipe.getID(), newPipe);
		pipeID = maxPipeID - 1;
	}
	return pipeID;
}

void GTS::searchPipes()
{
	if (pipes.empty()) {
		cout << "Предупреждение: Труба не создана" << endl;
		return;
	}
	std::vector<int> foundPipes;
	int value = {};

	readValidNumber(std::cin, value, "Найти по: 1-названию, 2-признаку «в ремонте»: ", 1, 2);
	if (value == 1) {
		searchByName(pipes, foundPipes);
	}
	else {
		searchByValue(pipes, foundPipes, "Введите 1-труба на ремонте, 0-труба в рабочем состоянии: ", false, true, checkByRepair);
	}

	readValidNumber(std::cin, value, "Уточнить: 1-все найденные, 2-конкретные id: ", 1, 2);
	if (value == 2) {
		foundPipes = inputSpecificIDs(pipes, foundPipes);
	}

	readValidNumber(std::cin, value, "Действие: 1-удалить, 2-редактировать: ", 1, 2);
	if (value == 1) {
		deletePipes(foundPipes);
	}
	else {
		editPipes(foundPipes);
	}
}

void GTS::searchStations()
{
	if (css.empty()) {
		cout << "Предупреждение: КС не создана" << endl;
		return;
	}
	std::vector<int> foundStations;
	int value = {};
	readValidNumber(std::cin, value, "Найти по: 1-названию, 2-по проценту незадействованных цехов: ", 1, 2);
	if (value == 1) {
		searchByName(css, foundStations);
	}
	else {
		searchByValue(css, foundStations, "Введите процент незадействованных цехов (<=): ", 0.0, 100.0, checkByWorkshops);
	}

	readValidNumber(std::cin, value, "Уточнить: 1-все найденные, 2-конкретные id: ", 1, 2);
	if (value == 2) {
		foundStations = inputSpecificIDs(css, foundStations);
	}

	readValidNumber(std::cin, value, "Действие: 1-удалить, 2-редактировать: ", 1, 2);
	if (value == 1) {
		deleteStations(foundStations);
	}
	else {
		editStations(foundStations);
	}
}

void GTS::connect()
{
	if (css.size() < 2) {
		cout << "Предупреждение: нельзя соединить объекты в газотранспортную сеть" << endl;
		return;
	}
	int inputCSID = inputStationId("Введите ID станции входа: ");
	int outputCSID = inputStationId("Введите ID станции выхода: ", inputCSID);
	int pipeDiameter = 0;
	readValidDiameter(std::cin, pipeDiameter, "Введите диаметр трубы ");
	int pipeID = findOrCreatePipe(pipeDiameter);
	connections.emplace(pipeID, pair{ inputCSID, outputCSID });
	cout << "Станция " << inputCSID << " соединена со станцией " << outputCSID << " трубой " << pipeID << endl;
}

void GTS::disconnect()
{
	if (connections.empty()) {
		cout << "Предупреждение: в газотранспортной сети отсутствуют объекты" << endl;
		return;
	}
	while (true) {
		int pipeID;
		readValidNumber(std::cin, pipeID, "Введите ID трубы: ", 1);
		if (isPipeConnected(pipeID)) {
			cout << "Газотранспортная сеть " << connections[pipeID].first << "->" << connections[pipeID].second << " отсоединена" << endl;
			connections.erase(pipeID);
			break;
		}
		else {
			cout << "Такого соединения не существует" << endl;
		}
	}
}

void GTS::sort()
{
	if (connections.empty()) {
		cout << "Предупреждение: в газотранспортной сети отсутствуют объекты" << endl;
		return;
	}

	unordered_map<int, int> degree = {}; // id CS -> кол-во полустепеней захода
	unordered_map<int, vector<int>> adjacent = {}; // id CS -> список полустепеней исхода outCSID

	for (const auto& [key, item] : connections) {
		adjacent[item.first].push_back(item.second);
		degree[item.first] += 0;
		degree[item.second] += 1;
	}

	queue<int> ready = {};
	for (const auto& [key, item] : degree) {
		if (item == 0) {
			ready.push(key);
		}
		else {
			continue;
		}
	}

	vector<int> order = {};
	while (!ready.empty()) {
		int current = ready.front();
		ready.pop();
		order.push_back(current);

		for (const auto& i : adjacent[current]) {
			--degree[i];
			if (degree[i] == 0) {
				ready.push(i);
			}
		}
	}

	if (order.size() < adjacent.size()) {
		cout << "В газотранспортной сети присутствует цикл, поэтому сортировка невозможна" << endl;
		return;
	}
	for (int i : order) {
		cout << i << " ";
	}
	cout << endl;
}

void GTS::max_performance()
{
	if (connections.empty()) {
		cout << "Предупреждение: в газотранспортной сети отсутствуют объекты" << endl;
		return;
	}
	int sourceID = inputStationId("Введите ID станции-источника: ");
	int sinkID = inputStationId("Введите ID станции-стока: ", sourceID);

	unordered_map<int, unordered_map<int, double>> capacity = {}; // id КС -> {id соседней КС -> остаточная производительность}
	for (const auto& [pipeID, item] : connections) {
		capacity[item.first][item.second] += pipes[pipeID].getPerformance(); // параллельные трубы складываются
		capacity[item.second][item.first] += 0; // обратное ребро остаточной сети
	}

	double maxFlow = 0;
	while (true) {
		unordered_map<int, int> previous = {}; // id КС -> предыдущая КС на пути
		queue<int> ready = {};
		previous[sourceID] = sourceID;
		ready.push(sourceID);
		while (!ready.empty() && previous.count(sinkID) == 0) {
			int current = ready.front();
			ready.pop();
			for (const auto& [next, residual] : capacity[current]) {
				if (residual > 0 && previous.count(next) == 0) {
					previous[next] = current;
					ready.push(next);
				}
			}
		}

		if (previous.count(sinkID) == 0) {
			break;
		}

		// узкое место: минимальный остаток на найденном пути
		double bottleneck = numeric_limits<double>::infinity();
		for (int cs = sinkID; cs != sourceID; cs = previous[cs]) {
			bottleneck = std::min(bottleneck, capacity[previous[cs]][cs]);
		}

		// пропускаем поток: прямое ребро уменьшаем, обратное увеличиваем
		for (int cs = sinkID; cs != sourceID; cs = previous[cs]) {
			capacity[previous[cs]][cs] -= bottleneck;
			capacity[cs][previous[cs]] += bottleneck;
		}
		maxFlow += bottleneck;
	}

	cout << "Максимальный поток из КС " << sourceID << " в КС " << sinkID << ": ";
	cout << format("{:.2f}", maxFlow) << " м³/сут" << endl;
}

void GTS::shortest_path()
{
	if (connections.empty()) {
		cout << "Предупреждение: в газотранспортной сети отсутствуют объекты" << endl;
		return;
	}
	int startID = inputStationId("Введите ID начальной станции: ");
	int endID = inputStationId("Введите ID конечной станции: ", startID);

	unordered_map<int, vector<pair<int, int>>> adjacent = {}; // id КС -> {id соседней КС, id трубы}
	for (const auto& [pipeID, item] : connections) {
		if (!pipes[pipeID].getUnderRepair()) {
			adjacent[item.first].push_back({ item.second, pipeID });
		}
	}

	constexpr double INF = numeric_limits<double>::infinity();
	unordered_map<int, double> dist = {}; // id КС -> текущее кратчайшее расстояние от start до него
	unordered_map<int, pair<int, int>> previous = {}; // id КС -> {предыдущая КС, труба}
	for (const auto& [csID, station] : css) {
		dist[csID] = INF;
	}
	dist[startID] = 0;

	priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> ready;
	ready.push({ 0, startID });

	while (!ready.empty()) {
		auto [currentDist, current] = ready.top();
		ready.pop();
		if (currentDist > dist[current]) {
			continue;
		}
		if (current == endID) {
			break;
		}
		for (const auto& [next, pipeID] : adjacent[current]) {
			double weight = pipes[pipeID].getLength();
			double newDist = dist[current] + weight;
			if (newDist < dist[next]) {
				dist[next] = newDist;
				previous[next] = { current, pipeID };
				ready.push({ newDist, next });
			}
		}
	}

	if (dist[endID] == INF) {
		cout << "Путь от КС " << startID << " до КС " << endID << " не существует" << endl;
		return;
	}

	// Восстановление пути: идём от конечной КС назад по previous
	vector<int> path = { endID };
	vector<int> pathPipes = {};
	for (int cs = endID; cs != startID; cs = previous[cs].first) {
		path.push_back(previous[cs].first);
		pathPipes.push_back(previous[cs].second);
	}
	reverse(path.begin(), path.end());
	reverse(pathPipes.begin(), pathPipes.end());

	cout << "Кратчайший путь: " << path[0];
	for (size_t i = 0; i < pathPipes.size(); i++) {
		cout << " (" << pathPipes[i] << ") " << path[i + 1];
	}
	cout << endl
		 << "Длина пути: " << format("{:.2f}", dist[endID]) << " км" << endl;
}
