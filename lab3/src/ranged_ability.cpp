#include "ranged_ability.h"

#include "game_world.h"
#include "robot.h"

namespace {
const int kEnergyCost = 15;
const int kRange = 3;
const int kUpgradeDamageBonus = 10;
}

RangedAbility::RangedAbility() : level_(1), bonus_damage_(0) {}

bool RangedAbility::Use(GameWorld& world, Robot& user, Position target_position) {
	int distance = user.GetPosition().DistanceTo(target_position);
	if (distance == 0 || distance > kRange) {
		return false;
	}
	int target_index = world.GetRobotIndexAt(target_position);
	if (target_index == -1) {
		return false;
	}
	Robot& target = world.GetRobotRef(target_index);
	if (target.IsEnemy() == user.IsEnemy()) {
		return false;
	}
	user.DealDamageTo(target, user.GetAttack() + bonus_damage_);
	if (target.IsAlive()) {
		target.AddStatus(status_factory_.CreateDefault(StatusType::kBurn));
	}
	return true;
}

int RangedAbility::GetRange() const {
	return kRange;
}

std::string RangedAbility::GetName() const {
	return "Дальний удар " + level_.Describe();
}

AbilityType RangedAbility::GetType() const {
	return AbilityType::kRanged;
}

int RangedAbility::GetEnergyCost() const {
	return kEnergyCost;
}

void RangedAbility::Upgrade() {
	level_.Increase();
	bonus_damage_ += kUpgradeDamageBonus;
}

int RangedAbility::GetLevel() const {
	return level_.GetValue();
}
