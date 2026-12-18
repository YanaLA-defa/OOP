#pragma once

#include <string>
#include <vector>

#include "event_buffer.h"
#include "game_event.h"
#include "game_field.h"
#include "game_settings.h"
#include "move_result.h"
#include "position.h"
#include "result_describer.h"
#include "robot.h"
#include "robot_factory.h"
#include "robot_spawner.h"
#include "status_factory.h"
#include "world_data.h"

class GameWorld {
public:
	GameWorld(const WorldData& data, const GameSettings& settings);

	GameWorld(const GameWorld&) = delete;
	GameWorld& operator=(const GameWorld&) = delete;
	GameWorld(GameWorld&&) = default;
	GameWorld& operator=(GameWorld&&) = default;

	WorldData Describe() const;

	int GetPlayerIndex() const;
	int GetRobotsCount() const;
	const Robot& GetRobot(int index) const;
	Robot& GetRobotRef(int index);
	int GetRobotIndexAt(Position position) const;
	std::string GetRobotLabel(int index) const;

	int GetFieldWidth() const;
	int GetFieldHeight() const;
	const Cell& GetCell(Position position) const;
	bool IsInsideField(Position position) const;
	bool IsCellPassable(Position position) const;
	bool IsFactoryAt(Position position) const;
	bool IsPositionOccupied(Position position) const;

	MoveResult MoveRobot(int index, int delta_x, int delta_y);

	bool IsPlayerAbilityLimitReached() const;
	void CountPlayerAbilityUse();

	bool CheckWin() const;
	bool CheckLose() const;

	void SpawnFactoryEnemies();
	void EndTurn();
	void UpdateVisibility();

	void RecordEvent(LogLevel level, const std::string& text);
	std::vector<GameEvent> TakeEvents();

private:
	void Validate() const;
	MoveResult PerformMove(int index, Position target, int delta_x, int delta_y,
						   int& occupant_index);
	void ReportMove(int index, Position target, int occupant_index, MoveResult result);
	void SpawnEnemyNear(const RobotFactory& factory);
	std::string FormatPosition(Position position) const;

	GameField field_;
	GameSettings settings_;
	RobotSpawner robot_spawner_;
	StatusFactory status_factory_;
	ResultDescriber result_describer_;
	EventBuffer events_;
	std::vector<Robot> robots_;
	std::vector<RobotFactory> factories_;
	int player_index_;
	Position player_start_;
	int factory_enemy_rank_;
	int abilities_used_this_turn_;
};
