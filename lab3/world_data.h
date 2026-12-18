#pragma once

#include <vector>

#include "cell_data.h"
#include "factory_data.h"
#include "position.h"
#include "robot_data.h"

struct WorldData {
	int width;
	int height;
	std::vector<CellData> cells;
	std::vector<RobotData> robots;
	std::vector<FactoryData> factories;
	int player_index;
	Position player_start;
	int factory_enemy_rank;
	int abilities_used_this_turn;
};
