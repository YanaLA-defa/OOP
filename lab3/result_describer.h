#pragma once

#include <string>

#include "ability_use_result.h"
#include "move_result.h"

class ResultDescriber {
public:
	std::string Describe(MoveResult result) const;
	std::string Describe(AbilityUseResult result) const;
};
