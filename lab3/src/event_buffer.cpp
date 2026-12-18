#include "event_buffer.h"

#include <utility>

void EventBuffer::Add(LogLevel level, const std::string& text) {
	events_.push_back(GameEvent{level, text});
}

std::vector<GameEvent> EventBuffer::TakeAll() {
	std::vector<GameEvent> result = std::move(events_);
	events_.clear();
	return result;
}
