#pragma once

#include "i_mergeable_status.h"
#include "i_status.h"
#include "i_timed_status.h"

class SlowStatus : public IStatus, public ITimedStatus, public IMergeableStatus {
public:
	SlowStatus(int duration, bool is_fresh);

	StatusType GetType() const override;
	std::string GetName() const override;
	StatusData Describe() const override;
	void Tick(Robot& target) override;
	bool IsExpired() const override;
	void Merge(const IStatus& other) override;

private:
	int duration_;
	bool is_fresh_;
};
