#pragma once

#include "difficulty.h"

struct GameSettings {
	Difficulty difficulty;
	int enemy_rank_bonus;
	bool single_ability_use_per_turn;
	bool random_status_each_turn;
	bool keep_statuses_between_levels;
	bool forbid_ability_upgrades;
};
