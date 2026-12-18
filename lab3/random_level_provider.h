#pragma once

#include "game_mode_id.h"
#include "game_settings.h"
#include "random_level_generator.h"
#include "world_data.h"

template <int kLevelCount>
class RandomLevelProvider {
	static_assert(kLevelCount > 0, "Number of levels must be positive");

public:
	bool HasLevel(int level_index) const {
		return level_index >= 0 && level_index < kLevelCount;
	}

	WorldData CreateLevel(int level_index, const GameSettings& settings) const {
		return generator_.Generate(level_index, settings);
	}

	GameModeId GetModeId() const {
		return GameModeId::kRandom;
	}

private:
	RandomLevelGenerator generator_;
};
