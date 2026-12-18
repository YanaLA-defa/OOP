#pragma once

#include <string>

#include "outcome_kind.h"

struct CommandOutcome {
	OutcomeKind kind;
	std::string message;
};
