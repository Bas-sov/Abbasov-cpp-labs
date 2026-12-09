#pragma once
#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>

template <typename T>
void readValidNumber(std::istream& in, T& value, const std::string& prompt, const T& a, const T& b = std::numeric_limits<T>::max())
{
	while (true) {
		std::cout << prompt;
		if (in.peek() == EOF) {
			std::exit(0); /// 0 - Нормальное завершение (EXIT_SUCCESS); 1 - Аварийное завершение (EXIT_FAILURE)
		}
		if (in.peek() == ' ' || in.peek() == '\t' || in.peek() == '\n') {
			std::cout << "Ошибка: значение начинается с пробела/табуляции/переноса строки" << std::endl;
			in.ignore(100, '\n');
			continue;
		}
		in >> value;
		if (in.fail() || in.peek() != '\n') {
			std::cout << "Ошибка: значение должно быть без лишних символов" << std::endl;
			in.clear();
			in.ignore(100, '\n');
			continue;
		}
		else if (value < a || value > b) {
			std::cout << "Ошибка: значение должно быть от " << a << " до " << b << std::endl;
			in.ignore(100, '\n');
			continue;
		}
		else {
			in.ignore(100, '\n');
			std::cerr << value << std::endl;
			break;
		}
	}
}

// читает строку из потока in (без пустых строк и пробелов по краям)
inline void readValidName(std::istream& in, std::string& str, const std::string& prompt)
{
	while (true) {
		std::cout << prompt;
		if (!getline(in, str)) {
			std::exit(0);
		}
		if (str.empty() || str[0] == ' ' || str[0] == '\t' ||
			str[str.size() - 1] == ' ' || str[str.size() - 1] == '\t') {
			std::cout << "Ошибка: некорректный ввод" << std::endl;
			continue;
		}
		else {
			std::cerr << str << std::endl;
			break;
		}
	}
}
class redirect_output_wrapper
{
private:
	std::ostream& stream;
	std::streambuf* const old_buf;

public:
	redirect_output_wrapper(std::ostream& src)
		: stream(src), old_buf(src.rdbuf())
	{
	} // rdbuf() - возращает указатель на текущий буфер поток ввод-вывода
	~redirect_output_wrapper()
	{
		stream.rdbuf(old_buf);
	} // rdbuf(new_buf) - устанавливает новый буфер потока и возвращает указатель на предыдущий буфер потока ввода-вывода
	void redirect(std::ostream& target)
	{
		stream.rdbuf(target.rdbuf());
	}
};