#include "teleport_ability.h"

#include <algorithm>

#include "game_world.h"
#include "robot.h"

namespace {
const int kStartEnergyCost = 30;
const int kMinEnergyCost = 5;
const int kEnergyCostReduction = 5;
const int kRange = 5;
}

TeleportAbility::TeleportAbility() : level_(1), energy_cost_(kStartEnergyCost) {}

bool TeleportAbility::Use(GameWorld& world, Robot& user, Position target_position) {
	int distance = user.GetPosition().DistanceTo(target_position);
	if (distance == 0 || distance > kRange) {
		return false;
	}
	if (!world.IsCellPassable(target_position) || world.IsPositionOccupied(target_position)) {
		return false;
	}
	user.SetPosition(target_position);
	return true;
}

int TeleportAbility::GetRange() const {
	return kRange;
}

std::string TeleportAbility::GetName() const {
	return "Телепортация " + level_.Describe();
}

AbilityType TeleportAbility::GetType() const {
	return AbilityType::kTeleport;
}

int TeleportAbility::GetEnergyCost() const {
	return energy_cost_;
}

void TeleportAbility::Upgrade() {
	level_.Increase();
	energy_cost_ = std::max(kMinEnergyCost, energy_cost_ - kEnergyCostReduction);
}

int TeleportAbility::GetLevel() const {
	return level_.GetValue();
}
