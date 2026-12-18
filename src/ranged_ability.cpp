#include "ranged_ability.h"

#include <memory>

#include "burn_status.h"
#include "game.h"
#include "robot.h"

namespace {
const int kEnergyCost = 15;
const int kRange = 3;
const int kUpgradeDamageBonus = 10;
const int kBurnDuration = 3;
const int kBurnDamage = 5;
}

RangedAbility::RangedAbility() : level_(1), bonus_damage_(0) {}

bool RangedAbility::Use(Game& game, Robot& user, Position target_position) {
	int distance = user.GetPosition().DistanceTo(target_position);
	if (distance == 0 || distance > kRange) {
		return false;
	}
	int target_index = game.GetRobotIndexAt(target_position);
	if (target_index == -1) {
		return false;
	}
	Robot& target = game.GetRobotRef(target_index);
	if (target.IsEnemy() == user.IsEnemy()) {
		return false;
	}
	user.DealDamageTo(target, user.GetAttack() + bonus_damage_);
	if (target.IsAlive()) {
		target.AddStatus(std::make_unique<BurnStatus>(kBurnDuration, kBurnDamage));
	}
	return true;
}

std::string RangedAbility::GetName() const {
	return "Дальний удар (Ур." + std::to_string(level_) + ")";
}

AbilityType RangedAbility::GetType() const {
	return AbilityType::kRanged;
}

int RangedAbility::GetEnergyCost() const {
	return kEnergyCost;
}

int RangedAbility::GetRange() const {
	return kRange;
}

bool RangedAbility::NeedsTarget() const {
	return true;
}

void RangedAbility::Upgrade() {
	++level_;
	bonus_damage_ += kUpgradeDamageBonus;
}

int RangedAbility::GetLevel() const {
	return level_;
}
