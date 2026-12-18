#pragma once

#include "i_status.h"

class ShieldStatus : public IStatus {
public:
	explicit ShieldStatus(int power);

	void Tick(Robot& target) override;
	bool IsExpired() const override;
	int AbsorbDamage(int damage) override;
	void Merge(const IStatus& other) override;
	StatusType GetType() const override;
	std::string GetName() const override;

private:
	int power_;
};
