#include "burn_status.h"

#include <algorithm>
#include <stdexcept>

#include "robot.h"

BurnStatus::BurnStatus(int duration, int damage) : duration_(duration), damage_(damage) {
	if (duration < 1 || damage < 0) {
		throw std::invalid_argument("Invalid burn parameters");
	}
}

void BurnStatus::Tick(Robot& target) {
	target.SetHealth(target.GetHealth() - damage_);
	--duration_;
}

bool BurnStatus::IsExpired() const {
	return duration_ <= 0;
}

int BurnStatus::AbsorbDamage(int damage) {
	return damage;
}

void BurnStatus::Merge(const IStatus& other) {
	const BurnStatus& other_burn = static_cast<const BurnStatus&>(other);
	duration_ += other_burn.duration_;
	damage_ = std::max(damage_, other_burn.damage_);
}

StatusType BurnStatus::GetType() const {
	return StatusType::kBurn;
}

std::string BurnStatus::GetName() const {
	return "Горение";
}
