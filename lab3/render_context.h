#pragma once

#include <string>
#include <vector>

#include "interaction_mode.h"
#include "position.h"

struct RenderContext {
	int level_number;
	std::string difficulty_text;
	std::vector<std::string> modifier_lines;
	InteractionMode mode;
	Position cursor;
	std::vector<std::string> menu_lines;
	std::vector<std::string> controls_lines;
	std::string message;
};
