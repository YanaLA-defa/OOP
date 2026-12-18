#include "key_reader.h"

#include <iostream>
#include <stdexcept>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

#ifdef _WIN32

char KeyReader::ReadKey() const {
	int key = _getch();
	if (key == 0 || key == 0xE0) {
		_getch();
		return 0;
	}
	return key == '\r' ? '\n' : static_cast<char>(key);
}

#else

char KeyReader::ReadKey() const {
	char key = 0;
	if (!isatty(STDIN_FILENO)) {
		if (!std::cin.get(key)) {
			throw std::runtime_error("Ввод завершён");
		}
		return key;
	}
	termios original;
	tcgetattr(STDIN_FILENO, &original);
	termios raw = original;
	raw.c_lflag &= ~static_cast<tcflag_t>(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &raw);
	ssize_t count = read(STDIN_FILENO, &key, 1);
	tcsetattr(STDIN_FILENO, TCSANOW, &original);
	if (count <= 0) {
		throw std::runtime_error("Ввод завершён");
	}
	return key == '\r' ? '\n' : key;
}

#endif
