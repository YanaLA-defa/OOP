#pragma once

#include <string>

#include "status_type.h"

class Robot;

class IStatus {
public:
	virtual ~IStatus() = default;

	virtual void Tick(Robot& target) = 0;
	virtual bool IsExpired() const = 0;
	virtual int AbsorbDamage(int damage) = 0;
	virtual void Merge(const IStatus& other) = 0;
	virtual StatusType GetType() const = 0;
	virtual std::string GetName() const = 0;
};
