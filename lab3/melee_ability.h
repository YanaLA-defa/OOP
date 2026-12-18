#pragma once

#include "ability_level.h"
#include "i_self_ability.h"
#include "status_factory.h"

class MeleeAbility : public ISelfAbility {
public:
	MeleeAbility();

	bool Use(GameWorld& world, Robot& user) override;
	std::string GetName() const override;
	AbilityType GetType() const override;
	int GetEnergyCost() const override;
	void Upgrade() override;
	int GetLevel() const override;

private:
	AbilityLevel level_;
	int radius_;
	StatusFactory status_factory_;
};
