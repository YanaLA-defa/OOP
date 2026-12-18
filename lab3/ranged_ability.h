#pragma once

#include "ability_level.h"
#include "i_targeted_ability.h"
#include "status_factory.h"

class RangedAbility : public ITargetedAbility {
public:
	RangedAbility();

	bool Use(GameWorld& world, Robot& user, Position target_position) override;
	int GetRange() const override;
	std::string GetName() const override;
	AbilityType GetType() const override;
	int GetEnergyCost() const override;
	void Upgrade() override;
	int GetLevel() const override;

private:
	AbilityLevel level_;
	int bonus_damage_;
	StatusFactory status_factory_;
};
