#pragma once

#include <string>
#include <vector>

#include "i_ability.h"
#include "level_up_reward.h"
#include "player_action.h"
#include "position.h"

class ConsoleInput {
public:
	PlayerAction AskPlayerAction();
	bool AskDirection(int& delta_x, int& delta_y);
	int AskAbilityIndex(const std::vector<IAbility*>& abilities, const std::string& title,
	                    bool is_cancel_allowed);
	bool AskTargetPosition(Position& target_position);
	LevelUpReward AskLevelUpReward();

private:
	bool TryReadInt(int& value);
	void DiscardRestOfLine();
};