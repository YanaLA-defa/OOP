#pragma once

#include <memory>
#include <vector>

#include "ability_factory.h"
#include "ability_type.h"
#include "console_input.h"
#include "i_ability.h"

class Game;
class Robot;

// Ход игрока: обработка его команд и выбор наград за повышение ранга.
class PlayerController {
public:
	explicit PlayerController(ConsoleInput* input);

	AbilityType ChooseStartAbility();
	void TakeTurn(Game& game);

private:
	void HandleMove(Game& game);
	void HandleAbilityUse(Game& game);
	void HandleLevelUp(Game& game);
	void ApplyLevelUpReward(Game& game, Robot& player);
	void AddNewAbility(Game& game, Robot& player,
					   std::vector<std::unique_ptr<IAbility>>& new_abilities);
	void UpgradeAbility(Game& game, Robot& player);
	std::vector<std::unique_ptr<IAbility>> CreateMissingAbilities(const Robot& player) const;
	std::vector<IAbility*> GetPointers(
		const std::vector<std::unique_ptr<IAbility>>& abilities) const;

	ConsoleInput* input_;
	AbilityFactory ability_factory_;
};
