#include "heal_ability.h"

#include "robot.h"

namespace {
const int kEnergyCost = 25;
const int kStartHealAmount = 30;
const int kUpgradeHealBonus = 10;
}

HealAbility::HealAbility() : level_(1), heal_amount_(kStartHealAmount) {}

// Лечит самого робота. Излишек сверх максимума Robot::Heal превращает в щит.
bool HealAbility::Use(Game&, Robot& user, Position) {
	user.Heal(heal_amount_);
	return true;
}

std::string HealAbility::GetName() const {
	return "Лечение (Ур." + std::to_string(level_) + ")";
}

AbilityType HealAbility::GetType() const {
	return AbilityType::kHeal;
}

int HealAbility::GetEnergyCost() const {
	return kEnergyCost;
}

int HealAbility::GetRange() const {
	return 0;
}

bool HealAbility::NeedsTarget() const {
	return false;
}

void HealAbility::Upgrade() {
	++level_;
	heal_amount_ += kUpgradeHealBonus;
}

int HealAbility::GetLevel() const {
	return level_;
}
