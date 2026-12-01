#pragma once

#include <string>

#include "status_type.h"

class Robot;

class IStatus {
public:
	virtual ~IStatus() = default;

	// Вызывается в конце каждого хода для робота, на котором лежит статус.
	virtual void Tick(Robot& target) = 0;
	virtual bool IsExpired() const = 0;
	// Принимает входящий урон, возвращает ту его часть, которая прошла дальше.
	virtual int AbsorbDamage(int damage) = 0;
	// Объединение с таким же по типу статусом.
	virtual void Merge(const IStatus& other) = 0;
	virtual StatusType GetType() const = 0;
	virtual std::string GetName() const = 0;
};
