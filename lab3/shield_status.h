#pragma once

#include "i_damage_absorber.h"
#include "i_mergeable_status.h"
#include "i_status.h"

class ShieldStatus : public IStatus, public IDamageAbsorber, public IMergeableStatus {
public:
	explicit ShieldStatus(int power);

	StatusType GetType() const override;
	std::string GetName() const override;
	StatusData Describe() const override;
	int AbsorbDamage(int damage) override;
	bool IsExhausted() const override;
	void Merge(const IStatus& other) override;

private:
	int power_;
};
