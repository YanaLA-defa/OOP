#pragma once

#include "game_exit.h"

class IGameSession {
public:
	virtual ~IGameSession() = default;

	virtual GameExit Run() = 0;
};
