#include "overload_status.h"

void OverloadStatus::Tick(Robot&) {}

bool OverloadStatus::IsExpired() const {
	return false;
}

int OverloadStatus::AbsorbDamage(int damage) {
	return damage;
}

void OverloadStatus::Merge(const IStatus&) {}

StatusType OverloadStatus::GetType() const {
	return StatusType::kOverload;
}

std::string OverloadStatus::GetName() const {
	return "Перегрузка";
}
