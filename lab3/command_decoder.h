#pragma once

#include <optional>

#include "command.h"

class CommandDecoder {
public:
	std::optional<int> GetSelectIndex(Command command) const;
	bool GetDirection(Command command, int& delta_x, int& delta_y) const;
};
