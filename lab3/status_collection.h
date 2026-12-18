#pragma once

#include <memory>
#include <string>
#include <vector>

#include "i_status.h"
#include "status_data.h"
#include "status_type.h"

class Robot;

class StatusCollection {
public:
	void Add(std::shared_ptr<IStatus> status);
	void Remove(StatusType type);
	bool Has(StatusType type) const;
	bool IsEmpty() const;
	std::string GetNames() const;
	std::vector<StatusData> Describe() const;

	int AbsorbDamage(int damage);
	void Tick(Robot& owner);

private:
	void RemoveFinished();

	std::vector<std::shared_ptr<IStatus>> statuses_;
};
