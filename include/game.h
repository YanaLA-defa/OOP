#pragma once

#include <string>
#include <vector>

#include "ability_type.h"
#include "bot_controller.h"
#include "console_input.h"
#include "game_field.h"
#include "move_result.h"
#include "player_controller.h"
#include "position.h"
#include "renderer.h"
#include "robot.h"
#include "robot_factory.h"
#include "robot_spawner.h"

// Игровой мир и правила: поле, роботы, заводы, ходы, движение и условия победы.
class Game {
public:
	Game(GameField field, Renderer* renderer, ConsoleInput* input);

	void Run();

	int GetPlayerIndex() const;
	int GetRobotsCount() const;
	const Robot& GetRobot(int index) const;
	Robot& GetRobotRef(int index);
	int GetRobotIndexAt(Position position) const;

	int GetFieldWidth() const;
	int GetFieldHeight() const;
	const Cell& GetCell(Position position) const;
	bool IsCellPassable(Position position) const;
	bool IsFactoryAt(Position position) const;
	bool IsPositionOccupied(Position position) const;

	// Один шаг робота. Если на клетке другой робот, происходит взаимодействие.
	MoveResult MoveRobot(int index, int delta_x, int delta_y);

	bool CheckWin() const;
	bool CheckLose() const;

	void Render() const;
	void ShowMessage(const std::string& message);
	void CycleRenderMode();

private:
	void SetUpRobots(AbilityType start_ability);
	void AddRobot(Robot robot, Position position);
	bool TryPlaceAtRandomPosition(Robot robot);
	void ProcessBotsTurn();
	void SpawnFactoryEnemies();
	void SpawnEnemyNear(const RobotFactory& factory);
	void EndTurn();
	void UpdateVisibility();
	bool IsGameOver() const;

	GameField field_;
	Renderer* renderer_;
	PlayerController player_controller_;
	BotController bot_controller_;
	RobotSpawner robot_spawner_;
	std::vector<Robot> robots_;
	std::vector<RobotFactory> factories_;
	int player_index_;
};
