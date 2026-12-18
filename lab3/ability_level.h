#pragma once

#include <string>

class AbilityLevel {
public:
	explicit AbilityLevel(int value);

	int GetValue() const;
	void Increase();
	std::string Describe() const;

private:
	int value_;
};
