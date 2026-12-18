#pragma once

#include "difficulty.h"
#include "game_settings.h"

class SettingsFactory {
public:
	GameSettings Create(Difficulty difficulty) const;

private:
	int GetEnemyRankBonus(Difficulty difficulty) const;
	int GetModifiersCount(Difficulty difficulty) const;
	void EnableModifier(GameSettings& settings, int modifier_index) const;
};
