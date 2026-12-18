#include "console_renderer.h"

#include <cstdlib>
#include <exception>
#include <iostream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {
const char kEscape = '\033';
const int kAnsiForegroundBase = 30;
const int kAnsiBackgroundBase = 40;
const int kThemeColorsBeforeBlack = 1;
}

ConsoleRenderer::ConsoleRenderer(const RenderTheme& theme)
	: theme_(theme), mode_(RenderMode::kStandard) {
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD console_mode = 0;
	if (GetConsoleMode(output, &console_mode)) {
		SetConsoleMode(output, console_mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
	}
#endif
}

void ConsoleRenderer::LoadTheme(const std::string& path) {
	try {
		theme_.LoadFromFile(path);
	} catch (const std::exception& error) {
		ShowNotification("Файл визуализации «" + path + "» некорректен (" + error.what() +
						 "). Используется стандартная визуализация.");
	}
}

void ConsoleRenderer::Render(const GameWorld& world, const RenderContext& context) {
	std::string frame;
	frame += "Уровень " + std::to_string(context.level_number) + " | Сложность: " +
			 context.difficulty_text + "\n";
	for (const std::string& line : context.modifier_lines) {
		frame += "Модификатор: " + line + "\n";
	}
	frame += BuildBoard(world, context);
	frame += "\nРежим отображения: " + GetModeName() + "\n";
	frame += BuildRobotsTable(world);
	frame += "\n";
	for (const std::string& line : context.menu_lines) {
		frame += line + "\n";
	}
	if (!context.message.empty()) {
		frame += "\n>> " + context.message + "\n";
	}
	frame += TakeNotifications();
	frame += BuildControls(context.controls_lines);
	ClearScreen();
	std::cout << frame << std::flush;
}

void ConsoleRenderer::RenderMenu(const std::string& title, const std::vector<std::string>& items,
								 const std::vector<std::string>& controls_lines) {
	std::string frame = title + "\n\n";
	for (const std::string& item : items) {
		frame += item + "\n";
	}
	frame += TakeNotifications();
	frame += BuildControls(controls_lines);
	ClearScreen();
	std::cout << frame << std::flush;
}

void ConsoleRenderer::ShowNotification(const std::string& text) {
	if (!text.empty()) {
		notifications_.push_back(text);
	}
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
	std::cout << kEscape << "[2J" << kEscape << "[H";
#endif
}

std::string ConsoleRenderer::BuildBoard(const GameWorld& world,
										const RenderContext& context) const {
	std::string board;
	const ThemeStyle& cursor_style = theme_.GetStyle(mode_, ThemeEntity::kCursor);
	for (int y = 0; y < world.GetFieldHeight(); ++y) {
		for (int x = 0; x < world.GetFieldWidth(); ++x) {
			Position position(x, y);
			ThemeEntity entity = ChooseEntity(world, position);
			const ThemeStyle& style = theme_.GetStyle(mode_, entity);
			board += Paint(style, style.symbol);
			bool is_cursor =
				context.mode == InteractionMode::kTargeting && position == context.cursor;
			board += is_cursor ? Paint(cursor_style, cursor_style.symbol) : " ";
		}
		board += "\n";
	}
	return board;
}

ThemeEntity ConsoleRenderer::ChooseEntity(const GameWorld& world, Position position) const {
	const Cell& cell = world.GetCell(position);
	if (!cell.IsVisible()) {
		if (cell.IsDiscovered() && world.IsFactoryAt(position)) {
			return ThemeEntity::kFactory;
		}
		if (cell.IsDiscovered() && !cell.IsPassable()) {
			return ThemeEntity::kWall;
		}
		return ThemeEntity::kHidden;
	}
	int robot_index = world.GetRobotIndexAt(position);
	if (robot_index != -1) {
		if (robot_index == world.GetPlayerIndex()) {
			return ThemeEntity::kPlayer;
		}
		return world.GetRobot(robot_index).IsEnemy() ? ThemeEntity::kEnemy : ThemeEntity::kAlly;
	}
	if (world.IsFactoryAt(position)) {
		return ThemeEntity::kFactory;
	}
	if (!cell.IsPassable()) {
		return ThemeEntity::kWall;
	}
	bool is_hard = cell.GetMoveCost() > 1;
	if (cell.HasStatuses()) {
		return is_hard ? ThemeEntity::kStatusHardFloor : ThemeEntity::kStatusFloor;
	}
	return is_hard ? ThemeEntity::kHardFloor : ThemeEntity::kFloor;
}

std::string ConsoleRenderer::Paint(const ThemeStyle& style, char symbol) const {
	std::string codes;
	if (style.foreground != ThemeColor::kDefault) {
		codes += std::to_string(kAnsiForegroundBase + static_cast<int>(style.foreground) -
								kThemeColorsBeforeBlack);
	}
	if (style.background != ThemeColor::kDefault) {
		if (!codes.empty()) {
			codes += ";";
		}
		codes += std::to_string(kAnsiBackgroundBase + static_cast<int>(style.background) -
								kThemeColorsBeforeBlack);
	}
	if (codes.empty()) {
		return std::string(1, symbol);
	}
	return std::string(1, kEscape) + "[" + codes + "m" + symbol + kEscape + "[0m";
}

std::string ConsoleRenderer::BuildRobotsTable(const GameWorld& world) const {
	std::string table = "\n--- Роботы ---\n";
	for (int i = 0; i < world.GetRobotsCount(); ++i) {
		const Robot& robot = world.GetRobot(i);
		if (!robot.IsAlive()) {
			continue;
		}
		table += world.GetRobotLabel(i) + " | Ранг: " + std::to_string(robot.GetRank()) +
				 " | HP: " + std::to_string(robot.GetHealth()) + "/" +
				 std::to_string(robot.GetMaxHealth()) +
				 " | EN: " + std::to_string(robot.GetEnergy()) + "/" +
				 std::to_string(robot.GetMaxEnergy()) +
				 " | MP: " + std::to_string(robot.GetCurrentMovePoints()) +
				 " | EXP: " + std::to_string(robot.GetExp()) + "/" +
				 std::to_string(robot.GetExpToLevel());
		if (robot.HasAnyStatus()) {
			table += " | " + robot.GetStatusesString();
		}
		table += "\n";
	}
	table += "--------------\n";
	return table;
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

std::string ConsoleRenderer::BuildControls(const std::vector<std::string>& controls_lines) const {
	std::string text = "\nУправление:\n";
	for (const std::string& line : controls_lines) {
		text += "  " + line + "\n";
	}
	return text;
}

std::string ConsoleRenderer::TakeNotifications() {
	std::string text;
	for (const std::string& notification : notifications_) {
		text += "\n! " + notification + "\n";
	}
	notifications_.clear();
	return text;
}
