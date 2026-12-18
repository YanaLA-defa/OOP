#pragma once

#include "i_status.h"

class BurnStatus : public IStatus {
public:
	BurnStatus(int duration, int damage);

	void Tick(Robot& target) override;
	bool IsExpired() const override;
	int AbsorbDamage(int damage) override;
	void Merge(const IStatus& other) override;
	StatusType GetType() const override;
	std::string GetName() const override;

private:
	int duration_;
	int damage_;
};
