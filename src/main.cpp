#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>
#include <utility>

#include "console_input.h"
#include "console_renderer.h"
#include "game.h"
#include "game_field.h"

int main() {
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	try {
		ConsoleRenderer renderer;
		ConsoleInput input;
		GameField field(15, 15);
		Game game(std::move(field), &renderer, &input);
		game.Run();
	} catch (const std::exception& error) {
		std::cerr << "Ошибка: " << error.what() << "\n";
		return 1;
	}
	return 0;
}
