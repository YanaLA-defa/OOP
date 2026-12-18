#include "melee_ability.h"

#include "game_world.h"
#include "robot.h"

namespace {
const int kEnergyCost = 20;
const int kStartRadius = 1;
}

MeleeAbility::MeleeAbility() : level_(1), radius_(kStartRadius) {}

bool MeleeAbility::Use(GameWorld& world, Robot& user) {
	bool has_hit_anyone = false;
	for (int i = 0; i < world.GetRobotsCount(); ++i) {
		Robot& target = world.GetRobotRef(i);
		if (!target.IsAlive() || target.IsEnemy() == user.IsEnemy()) {
			continue;
		}
		if (user.GetPosition().DistanceTo(target.GetPosition()) > radius_) {
			continue;
		}
		user.DealDamageTo(target, user.GetAttack());
		if (target.IsAlive()) {
			target.AddStatus(status_factory_.CreateDefault(StatusType::kOverload));
		}
		has_hit_anyone = true;
	}
	return has_hit_anyone;
}

std::string MeleeAbility::GetName() const {
	return "Удар вокруг " + level_.Describe();
}

AbilityType MeleeAbility::GetType() const {
	return AbilityType::kMelee;
}

int MeleeAbility::GetEnergyCost() const {
	return kEnergyCost;
}

void MeleeAbility::Upgrade() {
	level_.Increase();
	++radius_;
}

int MeleeAbility::GetLevel() const {
	return level_.GetValue();
}
