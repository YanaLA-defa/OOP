#pragma once

#include "i_status.h"

class OverloadStatus : public IStatus {
public:
	StatusType GetType() const override;
	std::string GetName() const override;
	StatusData Describe() const override;
};
