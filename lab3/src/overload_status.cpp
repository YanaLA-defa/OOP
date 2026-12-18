#include "overload_status.h"

StatusType OverloadStatus::GetType() const {
	return StatusType::kOverload;
}

std::string OverloadStatus::GetName() const {
	return "Перегрузка";
}

StatusData OverloadStatus::Describe() const {
	return StatusData{StatusType::kOverload, 0, 0};
}
