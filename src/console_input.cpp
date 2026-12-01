#include "console_input.h"

#include <iostream>
#include <limits>
#include <stdexcept>

PlayerAction ConsoleInput::AskPlayerAction() {
	while (true) {
		std::cout << "\nВыберите действие:\n"
				  << "1. Перемещение (w/a/s/d)\n"
				  << "2. Использовать способность\n"
				  << "3. Сменить режим отображения\n"
				  << "4. Закончить ход\n"
				  << "> ";
		int choice = 0;
		if (TryReadInt(choice)) {
			DiscardRestOfLine();
			switch (choice) {
				case 1:
					return PlayerAction::kMove;
				case 2:
					return PlayerAction::kUseAbility;
				case 3:
					return PlayerAction::kChangeRenderMode;
				case 4:
					return PlayerAction::kEndTurn;
				default:
					break;
			}
		}
		std::cout << "Неверный ввод.\n";
	}
}

bool ConsoleInput::AskDirection(int& delta_x, int& delta_y) {
	std::cout << "Куда идти (w/a/s/d): ";
	char key = 0;
	if (!(std::cin >> key)) {
		TryReadInt(delta_x);  // сбросит ошибку потока или сообщит о конце ввода
		return false;
	}
	DiscardRestOfLine();
	delta_x = 0;
	delta_y = 0;
	switch (key) {
		case 'w':
			delta_y = -1;
			return true;
		case 's':
			delta_y = 1;
			return true;
		case 'a':
			delta_x = -1;
			return true;
		case 'd':
			delta_x = 1;
			return true;
		default:
			return false;
	}
}

int ConsoleInput::AskAbilityIndex(const std::vector<IAbility*>& abilities,
								  const std::string& title, bool is_cancel_allowed) {
	while (true) {
		std::cout << "\n" << title << "\n";
		for (std::size_t i = 0; i < abilities.size(); ++i) {
			std::cout << i + 1 << ". " << abilities[i]->GetName()
					  << " (Энергия: " << abilities[i]->GetEnergyCost() << ")\n";
		}
		if (is_cancel_allowed) {
			std::cout << "0. Отмена\n";
		}
		std::cout << "> ";
		int choice = 0;
		if (TryReadInt(choice)) {
			DiscardRestOfLine();
			if (is_cancel_allowed && choice == 0) {
				return -1;
			}
			if (choice >= 1 && choice <= static_cast<int>(abilities.size())) {
				return choice - 1;
			}
		}
		std::cout << "Неверный ввод.\n";
	}
}

bool ConsoleInput::AskTargetPosition(Position& target_position) {
	std::cout << "Введите координаты цели (x y): ";
	int x = 0;
	int y = 0;
	if (!TryReadInt(x) || !TryReadInt(y)) {
		return false;
	}
	DiscardRestOfLine();
	target_position = Position(x, y);
	return true;
}

LevelUpReward ConsoleInput::AskLevelUpReward() {
	while (true) {
		std::cout << "\n=== ПОВЫШЕНИЕ РАНГА! ===\n"
				  << "Выберите награду:\n"
				  << "1. Получить новую способность\n"
				  << "2. Улучшить имеющуюся способность\n"
				  << "> ";
		int choice = 0;
		if (TryReadInt(choice)) {
			DiscardRestOfLine();
			if (choice == 1) {
				return LevelUpReward::kNewAbility;
			}
			if (choice == 2) {
				return LevelUpReward::kUpgradeAbility;
			}
		}
		std::cout << "Неверный ввод.\n";
	}
}

bool ConsoleInput::TryReadInt(int& value) {
	if (std::cin >> value) {
		return true;
	}
	if (std::cin.eof()) {
		throw std::runtime_error("Ввод завершён");
	}
	std::cin.clear();
	DiscardRestOfLine();
	return false;
}

void ConsoleInput::DiscardRestOfLine() {
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
