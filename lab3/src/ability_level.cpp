#include "ability_level.h"

#include <stdexcept>

AbilityLevel::AbilityLevel(int value) : value_(value) {
	if (value < 1) {
		throw std::invalid_argument("Уровень способности должен быть не меньше 1");
	}
}

int AbilityLevel::GetValue() const {
	return value_;
}

void AbilityLevel::Increase() {
	++value_;
}

std::string AbilityLevel::Describe() const {
	return "(Ур." + std::to_string(value_) + ")";
}
