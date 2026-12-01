#include "console_renderer.h"

#include <cstdlib>
#include <iostream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "game.h"

namespace {
const std::string kReset = "\033[0m";
const std::string kGreen = "\033[32m";
const std::string kCyan = "\033[36m";
const std::string kRed = "\033[31m";
const std::string kMagenta = "\033[35m";
const std::string kRedBackground = "\033[41m";
const std::string kYellowBackground = "\033[43m";
const std::string kGreenBackground = "\033[42m";
}  

ConsoleRenderer::ConsoleRenderer() : mode_(RenderMode::kStandard) {
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
#endif
}

void ConsoleRenderer::Render(const Game& game) {
	ClearScreen();
	for (int y = 0; y < game.GetFieldHeight(); ++y) {
		for (int x = 0; x < game.GetFieldWidth(); ++x) {
			std::cout << GetCellSymbol(game, Position(x, y));
		}
		std::cout << "\n";
	}
	std::cout << "\nРежим отображения: " << GetModeName() << "\n";
	PrintRobotsStatus(game);
	PrintMessages();
}

void ConsoleRenderer::ShowMessage(const std::string& message) {
	pending_messages_.push_back(message);
}

void ConsoleRenderer::CycleMode() {
	switch (mode_) {
		case RenderMode::kStandard:
			mode_ = RenderMode::kHighlightEnemies;
			break;
		case RenderMode::kHighlightEnemies:
			mode_ = RenderMode::kHighlightWalls;
			break;
		case RenderMode::kHighlightWalls:
			mode_ = RenderMode::kHighlightStatuses;
			break;
		case RenderMode::kHighlightStatuses:
			mode_ = RenderMode::kStandard;
			break;
	}
}

void ConsoleRenderer::ClearScreen() const {
#ifdef _WIN32
	std::system("cls");
#else
	std::system("clear");
#endif
}

std::string ConsoleRenderer::GetCellSymbol(const Game& game, Position position) const {
	const Cell& cell = game.GetCell(position);
	if (!cell.IsVisible()) {
		return GetRememberedSymbol(game, position);
	}
	int robot_index = game.GetRobotIndexAt(position);
	if (robot_index != -1) {
		return GetRobotSymbol(game, robot_index);
	}
	if (game.IsFactoryAt(position)) {
		return Colorize("F ", kMagenta);
	}
	if (!cell.IsPassable()) {
		return GetWallSymbol();
	}
	std::string symbol = cell.GetMoveCost() > 1 ? "~ " : ". ";
	if (mode_ == RenderMode::kHighlightStatuses && cell.HasStatuses()) {
		return Colorize(symbol, kGreenBackground);
	}
	return symbol;
}

// Вне поля зрения известны только то, что игрок уже видел: стены и завод.
std::string ConsoleRenderer::GetRememberedSymbol(const Game& game, Position position) const {
	const Cell& cell = game.GetCell(position);
	if (cell.IsDiscovered()) {
		if (game.IsFactoryAt(position)) {
			return Colorize("F ", kMagenta);
		}
		if (!cell.IsPassable()) {
			return GetWallSymbol();
		}
	}
	return "? ";
}

std::string ConsoleRenderer::GetRobotSymbol(const Game& game, int robot_index) const {
	if (robot_index == game.GetPlayerIndex()) {
		return Colorize("P ", kGreen);
	}
	if (!game.GetRobot(robot_index).IsEnemy()) {
		return Colorize("A ", kCyan);
	}
	if (mode_ == RenderMode::kHighlightEnemies) {
		return Colorize("E ", kRedBackground);
	}
	return Colorize("E ", kRed);
}

std::string ConsoleRenderer::GetWallSymbol() const {
	if (mode_ == RenderMode::kHighlightWalls) {
		return Colorize("# ", kYellowBackground);
	}
	return "# ";
}

std::string ConsoleRenderer::GetModeName() const {
	switch (mode_) {
		case RenderMode::kHighlightEnemies:
			return "Подсветка врагов";
		case RenderMode::kHighlightWalls:
			return "Подсветка стен";
		case RenderMode::kHighlightStatuses:
			return "Подсветка клеток со статусами";
		case RenderMode::kStandard:
			break;
	}
	return "Стандартный";
}

std::string ConsoleRenderer::Colorize(const std::string& symbol,
									  const std::string& color) const {
	return color + symbol + kReset;
}

void ConsoleRenderer::PrintRobotsStatus(const Game& game) const {
	std::cout << "\n--- Роботы ---\n";
	for (int i = 0; i < game.GetRobotsCount(); ++i) {
		const Robot& robot = game.GetRobot(i);
		if (!robot.IsAlive()) {
			continue;
		}
		std::string type = "Союзник";
		if (i == game.GetPlayerIndex()) {
			type = "Игрок  ";
		} else if (robot.IsEnemy()) {
			type = "Враг   ";
		}
		std::cout << type << " #" << i << " | HP: " << robot.GetHealth() << "/"
				  << robot.GetMaxHealth() << " | EN: " << robot.GetEnergy() << "/"
				  << robot.GetMaxEnergy() << " | MP: " << robot.GetCurrentMovePoints()
				  << " | EXP: " << robot.GetExp() << "/" << robot.GetExpToLevel();
		if (robot.HasAnyStatus()) {
			std::cout << " | " << robot.GetStatusesString();
		}
		std::cout << "\n";
	}
	std::cout << "--------------\n";
}

void ConsoleRenderer::PrintMessages() {
	for (const std::string& message : pending_messages_) {
		std::cout << message << "\n";
	}
	pending_messages_.clear();
}
