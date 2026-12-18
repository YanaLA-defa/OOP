#include "shield_status.h"

#include <stdexcept>

ShieldStatus::ShieldStatus(int power) : power_(power) {
	if (power < 1) {
		throw std::invalid_argument("Прочность щита должна быть не меньше 1");
	}
}

StatusType ShieldStatus::GetType() const {
	return StatusType::kShield;
}

std::string ShieldStatus::GetName() const {
	return "Щит";
}

StatusData ShieldStatus::Describe() const {
	return StatusData{StatusType::kShield, power_, 0};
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

bool ShieldStatus::IsExhausted() const {
	return power_ <= 0;
}

void ShieldStatus::Merge(const IStatus& other) {
	power_ += static_cast<const ShieldStatus&>(other).power_;
}
