#pragma once

#include "i_ability.h"

class TeleportAbility : public IAbility {
public:
	TeleportAbility();

	bool Use(Game& game, Robot& user, Position target_position) override;
	std::string GetName() const override;
	AbilityType GetType() const override;
	int GetEnergyCost() const override;
	int GetRange() const override;
	bool NeedsTarget() const override;
	void Upgrade() override;
	int GetLevel() const override;

private:
	int level_;
	int energy_cost_;
};
