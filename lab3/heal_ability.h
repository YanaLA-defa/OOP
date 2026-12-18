#pragma once

#include "ability_level.h"
#include "i_self_ability.h"

class HealAbility : public ISelfAbility {
public:
	HealAbility();

	bool Use(GameWorld& world, Robot& user) override;
	std::string GetName() const override;
	AbilityType GetType() const override;
	int GetEnergyCost() const override;
	void Upgrade() override;
	int GetLevel() const override;

private:
	AbilityLevel level_;
	int heal_amount_;
};
