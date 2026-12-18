#pragma once

#include <string>
#include <vector>

#include "game_event.h"

class EventBuffer {
public:
	void Add(LogLevel level, const std::string& text);
	std::vector<GameEvent> TakeAll();

private:
	std::vector<GameEvent> events_;
};
