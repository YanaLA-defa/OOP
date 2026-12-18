#pragma once

#include "game_mode_id.h"
#include "game_settings.h"
#include "world_data.h"

struct GameSnapshot {
	GameModeId mode;
	GameSettings settings;
	int level_index;
	WorldData world;
};
