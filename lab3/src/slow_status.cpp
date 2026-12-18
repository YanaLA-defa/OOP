#include "slow_status.h"

#include <stdexcept>

SlowStatus::SlowStatus(int duration, bool is_fresh) : duration_(duration), is_fresh_(is_fresh) {
	if (duration < 1) {
		throw std::invalid_argument("Длительность замедления должна быть не меньше 1");
	}
}

StatusType SlowStatus::GetType() const {
	return StatusType::kSlow;
}

std::string SlowStatus::GetName() const {
	return "Замедление";
}

StatusData SlowStatus::Describe() const {
	return StatusData{StatusType::kSlow, duration_, is_fresh_ ? 1 : 0};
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

void SlowStatus::Merge(const IStatus& other) {
	duration_ += static_cast<const SlowStatus&>(other).duration_;
}
