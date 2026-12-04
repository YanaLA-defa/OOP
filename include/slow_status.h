#pragma once

#include "i_status.h"

class SlowStatus : public IStatus {
public:
	explicit SlowStatus(int duration);

	void Tick(Robot& target) override;
	bool IsExpired() const override;
	int AbsorbDamage(int damage) override;
	void Merge(const IStatus& other) override;
	StatusType GetType() const override;
	std::string GetName() const override;

private:
	int duration_;
	bool is_fresh_;
};
