#include "status_factory.h"

#include <stdexcept>

#include "burn_status.h"
#include "overload_status.h"
#include "shield_status.h"
#include "slow_status.h"

namespace {
const int kDefaultSlowDuration = 1;
const int kDefaultBurnDuration = 3;
const int kDefaultBurnDamage = 5;
const int kDefaultShieldPower = 10;
}

std::shared_ptr<IStatus> StatusFactory::Create(const StatusData& data) const {
	switch (data.type) {
		case StatusType::kSlow:
			return std::make_shared<SlowStatus>(data.first_value, data.second_value != 0);
		case StatusType::kOverload:
			return std::make_shared<OverloadStatus>();
		case StatusType::kBurn:
			return std::make_shared<BurnStatus>(data.first_value, data.second_value);
		case StatusType::kShield:
			return std::make_shared<ShieldStatus>(data.first_value);
	}
	throw std::invalid_argument("Неизвестный тип статуса");
}

StatusData StatusFactory::CreateDefaultData(StatusType type) const {
	switch (type) {
		case StatusType::kSlow:
			return StatusData{type, kDefaultSlowDuration, 1};
		case StatusType::kOverload:
			return StatusData{type, 0, 0};
		case StatusType::kBurn:
			return StatusData{type, kDefaultBurnDuration, kDefaultBurnDamage};
		case StatusType::kShield:
			return StatusData{type, kDefaultShieldPower, 0};
	}
	throw std::invalid_argument("Неизвестный тип статуса");
}

std::shared_ptr<IStatus> StatusFactory::CreateDefault(StatusType type) const {
	return Create(CreateDefaultData(type));
}

std::vector<StatusType> StatusFactory::GetAllTypes() const {
	return {StatusType::kSlow, StatusType::kOverload, StatusType::kBurn, StatusType::kShield};
}
