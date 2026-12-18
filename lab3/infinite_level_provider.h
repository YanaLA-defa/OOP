#pragma once

#include "game_mode_id.h"
#include "game_settings.h"
#include "random_level_generator.h"
#include "world_data.h"

class InfiniteLevelProvider {
public:
	bool HasLevel(int level_index) const;
	WorldData CreateLevel(int level_index, const GameSettings& settings) const;
	GameModeId GetModeId() const;

private:
	RandomLevelGenerator generator_;
};
