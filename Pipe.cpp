#include "Pipe.h"
#include <iostream>
#include <fstream>
#include <cmath>
#include "Utils.h"

using namespace std;

bool isValidDiameter(int diameter)
{
	for (int validDiameter : PIPE_DIAMETERS) {
		if (diameter == validDiameter) {
			return true;
		}
	}
	return false;
}

void readValidDiameter(std::istream& in, int& diameter, const std::string& prompt)
{
	string fullPrompt = prompt + "(";
	for (size_t i = 0; i < PIPE_DIAMETERS.size(); i++) {
		fullPrompt += to_string(PIPE_DIAMETERS[i]);
		fullPrompt += (i + 1 < PIPE_DIAMETERS.size()) ? ", " : " мм): ";
	}
	while (true) {
		readValidNumber(in, diameter, fullPrompt, PIPE_DIAMETERS.front(), PIPE_DIAMETERS.back());
		if (isValidDiameter(diameter)) {
			break;
		}
		cout << "Ошибка: такого диаметра нет среди допустимых" << endl;
	}
}
int Pipe::getID() const
{
	return id;
}

void Pipe::setID(int newId)
{
	id = newId;
}

std::string Pipe::getName() const
{
	return name;
}

double Pipe::getLength() const
{
	return length;
}

int Pipe::getDiameter() const
{
	return diameter;
}

double Pipe::getPerformance() const
{
	if (underRepair) {
		return 0;
	}
	return 0.0384 * sqrt(pow(diameter * 0.001, 5) / (length * 1000)) * 60 * 60 * 24; // в м³/сут
}

void Pipe::inputForConnection(int d)
{
	readValidName(cin, name, "Введите название трубы: ");
	readValidNumber(cin, length, "Введите длину трубы (в километрах): ", 1.0);
	diameter = d;
	underRepair = false;
}

bool Pipe::getUnderRepair() const
{
	return underRepair;
}

void Pipe::editUnderRepair()
{
	underRepair = !(underRepair);
}

std::istream& operator>>(istream& in, Pipe& p)
{
	readValidName(in, p.name, "Введите название трубы: ");
	readValidNumber(in, p.length, "Введите длину трубы (в километрах): ", 1.0);
	readValidDiameter(in, p.diameter, "Введите диаметр трубы ");
	readValidNumber(in, p.underRepair, "Введите состояние трубы (1 - на ремонте, 0 - в рабочем состоянии): ", false, true);
	return in;
}

std::ifstream& operator>>(ifstream& inF, Pipe& p)
{
	inF >> p.id;
	inF.ignore(100, '\n');
	getline(inF, p.name);
	inF >> p.length;
	inF >> p.diameter;
	inF >> p.underRepair;
	return inF;
}

std::ostream& operator<<(ostream& out, const Pipe& p)
{
	out << "ID трубы: " << p.id << endl;
	out << "Название трубы: " << p.name << endl;
	out << "Длина трубы: " << p.length << " км" << endl;
	out << "Диаметр трубы: " << p.diameter << " мм" << endl;
	out << "Состояние трубы: " << (p.underRepair ? "На ремонте" : "В рабочем состоянии") << endl;
	return out;
}

std::ofstream& operator<<(ofstream& outF, const Pipe& p)
{
	outF << p.id << endl;
	outF << p.name << endl;
	outF << p.length << endl;
	outF << p.diameter << endl;
	outF << p.underRepair << endl;
	return outF;
}