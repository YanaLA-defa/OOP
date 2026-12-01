#pragma once

#include <string>

class Game;

class Renderer {
public:
	virtual ~Renderer() = default;

	virtual void Render(const Game& game) = 0;
	// Сообщение будет показано при ближайшей отрисовке.
	virtual void ShowMessage(const std::string& message) = 0;
	virtual void CycleMode() = 0;
};
