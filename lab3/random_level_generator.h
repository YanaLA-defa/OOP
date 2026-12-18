#pragma once

#include "cell_data.h"
#include "game_settings.h"
#include "position.h"
#include "robot_spawner.h"
#include "status_factory.h"
#include "world_data.h"

class RandomLevelGenerator {
public:
	WorldData Generate(int level_index, const GameSettings& settings) const;

private:
	CellData CreateRandomCell(Position position, int width, int height, int level_index) const;
	void AddRandomStatuses(CellData& cell, int level_index) const;
	bool IsFreeForRobot(const WorldData& world, Position position) const;
	void PlaceRobots(WorldData& world, int allies_count, int enemies_count, int enemy_rank) const;

	RobotSpawner robot_spawner_;
	StatusFactory status_factory_;
};
