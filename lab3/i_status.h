#pragma once

#include <string>

#include "status_data.h"
#include "status_type.h"

class IStatus {
public:
	virtual ~IStatus() = default;

	virtual StatusType GetType() const = 0;
	virtual std::string GetName() const = 0;
	virtual StatusData Describe() const = 0;
};
