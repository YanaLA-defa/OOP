#include "shield_status.h"

#include <stdexcept>

ShieldStatus::ShieldStatus(int power) : power_(power) {
	if (power < 1) {
		throw std::invalid_argument("Shield power must be at least 1");
	}
}

void ShieldStatus::Tick(Robot&) {}

bool ShieldStatus::IsExpired() const {
	return power_ <= 0;
}

int ShieldStatus::AbsorbDamage(int damage) {
	if (damage >= power_) {
		int remaining_damage = damage - power_;
		power_ = 0;
		return remaining_damage;
	}
	power_ -= damage;
	return 0;
}

void ShieldStatus::Merge(const IStatus& other) {
	power_ += static_cast<const ShieldStatus&>(other).power_;
}

StatusType ShieldStatus::GetType() const {
	return StatusType::kShield;
}

std::string ShieldStatus::GetName() const {
	return "Щит";
}
