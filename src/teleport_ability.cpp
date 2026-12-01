#include "teleport_ability.h"

#include <algorithm>

#include "game.h"
#include "robot.h"

namespace {
const int kStartEnergyCost = 30;
const int kMinEnergyCost = 5;
const int kEnergyCostReduction = 5;
const int kRange = 5;
}  // namespace

TeleportAbility::TeleportAbility() : level_(1), energy_cost_(kStartEnergyCost) {}

bool TeleportAbility::Use(Game& game, Robot& user, Position target_position) {
	int distance = user.GetPosition().DistanceTo(target_position);
	if (distance == 0 || distance > kRange) {
		return false;
	}
	if (!game.IsCellPassable(target_position) || game.IsPositionOccupied(target_position)) {
		return false;
	}
	user.SetPosition(target_position);
	return true;
}

std::string TeleportAbility::GetName() const {
	return "Телепортация (Ур." + std::to_string(level_) + ")";
}

AbilityType TeleportAbility::GetType() const {
	return AbilityType::kTeleport;
}

int TeleportAbility::GetEnergyCost() const {
	return energy_cost_;
}

int TeleportAbility::GetRange() const {
	return kRange;
}

bool TeleportAbility::NeedsTarget() const {
	return true;
}

void TeleportAbility::Upgrade() {
	++level_;
	energy_cost_ = std::max(kMinEnergyCost, energy_cost_ - kEnergyCostReduction);
}

int TeleportAbility::GetLevel() const {
	return level_;
}
