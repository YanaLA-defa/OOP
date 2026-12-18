#pragma once

class IDamageAbsorber {
public:
	virtual ~IDamageAbsorber() = default;

	virtual int AbsorbDamage(int damage) = 0;
	virtual bool IsExhausted() const = 0;
};
