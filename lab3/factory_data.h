#pragma once

#include "position.h"

struct FactoryData {
	Position top_left;
	int spawn_interval;
	int turns_since_spawn;
};
