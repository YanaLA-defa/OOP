#pragma once

#include <vector>

#include "status_data.h"

struct CellData {
	bool is_passable;
	int move_cost;
	bool is_discovered;
	std::vector<StatusData> statuses;
};
