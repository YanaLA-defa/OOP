#pragma once

#include "bot_controller.h"

class GameWorld;

class TurnProcessor {
public:
	void ProcessAfterPlayerTurn(GameWorld& world);

private:
	BotController bot_controller_;
};
