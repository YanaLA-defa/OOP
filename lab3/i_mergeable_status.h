#pragma once

#include "i_status.h"

class IMergeableStatus {
public:
	virtual ~IMergeableStatus() = default;

	virtual void Merge(const IStatus& other) = 0;
};
