#pragma once

class Robot;

class ITimedStatus {
public:
	virtual ~ITimedStatus() = default;

	virtual void Tick(Robot& target) = 0;
	virtual bool IsExpired() const = 0;
};
