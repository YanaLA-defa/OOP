#pragma once

#include "i_mergeable_status.h"
#include "i_status.h"
#include "i_timed_status.h"

class BurnStatus : public IStatus, public ITimedStatus, public IMergeableStatus {
public:
	BurnStatus(int duration, int damage);

	StatusType GetType() const override;
	std::string GetName() const override;
	StatusData Describe() const override;
	void Tick(Robot& target) override;
	bool IsExpired() const override;
	void Merge(const IStatus& other) override;

private:
	int duration_;
	int damage_;
};
