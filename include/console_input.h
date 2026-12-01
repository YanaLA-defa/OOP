#pragma once

#include <string>
#include <vector>

#include "i_ability.h"
#include "level_up_reward.h"
#include "player_action.h"
#include "position.h"

// Весь консольный ввод игрока: меню, выбор способностей, направления и цели.
class ConsoleInput {
public:
	PlayerAction AskPlayerAction();
	// Возвращает false, если введено неверное направление.
	bool AskDirection(int& delta_x, int& delta_y);
	// Возвращает индекс способности или -1, если игрок отменил выбор.
	int AskAbilityIndex(const std::vector<IAbility*>& abilities, const std::string& title,
						bool is_cancel_allowed);
	// Возвращает false, если координаты введены неверно.
	bool AskTargetPosition(Position& target_position);
	LevelUpReward AskLevelUpReward();

private:
	bool TryReadInt(int& value);
	void DiscardRestOfLine();
};
