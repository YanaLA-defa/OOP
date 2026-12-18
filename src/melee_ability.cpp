#include "melee_ability.h"

#include <memory>

#include "game.h"
#include "overload_status.h"
#include "robot.h"

namespace {
const int kEnergyCost = 20;
const int kStartRadius = 1;
}

MeleeAbility::MeleeAbility() : level_(1), radius_(kStartRadius) {}

bool MeleeAbility::Use(Game& game, Robot& user, Position) {
	bool has_hit_anyone = false;
	for (int i = 0; i < game.GetRobotsCount(); ++i) {
		Robot& target = game.GetRobotRef(i);
		if (!target.IsAlive() || target.IsEnemy() == user.IsEnemy()) {
			continue;
		}
		if (user.GetPosition().DistanceTo(target.GetPosition()) > radius_) {
			continue;
		}
		user.DealDamageTo(target, user.GetAttack());
		if (target.IsAlive()) {
			target.AddStatus(std::make_unique<OverloadStatus>());
		}
		has_hit_anyone = true;
	}
	return has_hit_anyone;
}

std::string MeleeAbility::GetName() const {
	return "Удар вокруг (Ур." + std::to_string(level_) + ")";
}

AbilityType MeleeAbility::GetType() const {
	return AbilityType::kMelee;
}

int MeleeAbility::GetEnergyCost() const {
	return kEnergyCost;
}

int MeleeAbility::GetRange() const {
	return radius_;
}

bool MeleeAbility::NeedsTarget() const {
	return false;
}

void MeleeAbility::Upgrade() {
	++level_;
	++radius_;
}

int MeleeAbility::GetLevel() const {
	return level_;
}
