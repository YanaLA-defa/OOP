#include "slow_status.h"

#include <stdexcept>

SlowStatus::SlowStatus(int duration) : duration_(duration), is_fresh_(true) {
	if (duration < 1) {
		throw std::invalid_argument("Slow duration must be at least 1");
	}
}

void SlowStatus::Tick(Robot&) {
	if (is_fresh_) {
		is_fresh_ = false;
		return;
	}
	--duration_;
}

bool SlowStatus::IsExpired() const {
	return duration_ <= 0;
}

int SlowStatus::AbsorbDamage(int damage) {
	return damage;
}

void SlowStatus::Merge(const IStatus& other) {
	duration_ += static_cast<const SlowStatus&>(other).duration_;
}

StatusType SlowStatus::GetType() const {
	return StatusType::kSlow;
}

std::string SlowStatus::GetName() const {
	return "Замедление";
}
