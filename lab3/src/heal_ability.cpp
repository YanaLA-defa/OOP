#include "heal_ability.h"

#include "robot.h"

namespace {
const int kEnergyCost = 25;
const int kStartHealAmount = 30;
const int kUpgradeHealBonus = 10;
}

HealAbility::HealAbility() : level_(1), heal_amount_(kStartHealAmount) {}

bool HealAbility::Use(GameWorld&, Robot& user) {
	user.Heal(heal_amount_);
	return true;
}

std::string HealAbility::GetName() const {
	return "Лечение " + level_.Describe();
}

AbilityType HealAbility::GetType() const {
	return AbilityType::kHeal;
}

int HealAbility::GetEnergyCost() const {
	return kEnergyCost;
}

void HealAbility::Upgrade() {
	level_.Increase();
	heal_amount_ += kUpgradeHealBonus;
}

int HealAbility::GetLevel() const {
	return level_.GetValue();
}
