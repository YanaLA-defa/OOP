#pragma once

#include <string>
#include <vector>

#include "game_settings.h"

class SettingsDescriber {
public:
	std::string DescribeDifficulty(const GameSettings& settings) const;
	std::vector<std::string> DescribeModifiers(const GameSettings& settings) const;
};
