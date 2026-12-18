#pragma once

#include <string>

#include "log_level.h"

struct GameEvent {
	LogLevel level;
	std::string text;
};
