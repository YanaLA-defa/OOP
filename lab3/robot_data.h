#pragma once

#include <vector>

#include "ability_data.h"
#include "robot_state.h"
#include "status_data.h"

struct RobotData {
	RobotState state;
	std::vector<AbilityData> abilities;
	std::vector<StatusData> statuses;
};
