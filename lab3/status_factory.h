#pragma once

#include <memory>
#include <vector>

#include "i_status.h"
#include "status_data.h"
#include "status_type.h"

class StatusFactory {
public:
	std::shared_ptr<IStatus> Create(const StatusData& data) const;
	StatusData CreateDefaultData(StatusType type) const;
	std::shared_ptr<IStatus> CreateDefault(StatusType type) const;
	std::vector<StatusType> GetAllTypes() const;
};
