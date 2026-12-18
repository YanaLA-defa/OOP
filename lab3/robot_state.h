#pragma once

#include "position.h"
#include "robot_stats.h"

struct RobotState {
	bool is_enemy;
	RobotStats stats;
	int rank;
	int move_points;
	int pending_level_ups;
	Position position;
};
