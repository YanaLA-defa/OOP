#include "settings_factory.h"

#include <cstdlib>
#include <utility>
#include <vector>

namespace {
const int kModifiersTotal = 4;
}

GameSettings SettingsFactory::Create(Difficulty difficulty) const {
	GameSettings settings;
	settings.difficulty = difficulty;
	settings.enemy_rank_bonus = GetEnemyRankBonus(difficulty);
	settings.single_ability_use_per_turn = false;
	settings.random_status_each_turn = false;
	settings.keep_statuses_between_levels = false;
	settings.forbid_ability_upgrades = false;

	std::vector<int> modifiers;
	for (int index = 0; index < kModifiersTotal; ++index) {
		modifiers.push_back(index);
	}
	int count = GetModifiersCount(difficulty);
	for (int taken = 0; taken < count; ++taken) {
		std::size_t remaining = modifiers.size() - taken;
		std::size_t pick = taken + static_cast<std::size_t>(std::rand()) % remaining;
		std::swap(modifiers[taken], modifiers[pick]);
		EnableModifier(settings, modifiers[taken]);
	}
	return settings;
}

int SettingsFactory::GetEnemyRankBonus(Difficulty difficulty) const {
	switch (difficulty) {
		case Difficulty::kEasy:
			return 0;
		case Difficulty::kNormal:
			return 1;
		case Difficulty::kHard:
			return 2;
	}
	return 0;
}

int SettingsFactory::GetModifiersCount(Difficulty difficulty) const {
	switch (difficulty) {
		case Difficulty::kEasy:
			return 0;
		case Difficulty::kNormal:
			return 1;
		case Difficulty::kHard:
			return 2;
	}
	return 0;
}

void SettingsFactory::EnableModifier(GameSettings& settings, int modifier_index) const {
	switch (modifier_index) {
		case 0:
			settings.single_ability_use_per_turn = true;
			break;
		case 1:
			settings.random_status_each_turn = true;
			break;
		case 2:
			settings.keep_statuses_between_levels = true;
			break;
		default:
			settings.forbid_ability_upgrades = true;
			break;
	}
}
