#include "turn_processor.h"

#include "game_world.h"

void TurnProcessor::ProcessAfterPlayerTurn(GameWorld& world) {
	for (int i = 0; i < world.GetRobotsCount(); ++i) {
		if (world.CheckLose()) {
			break;
		}
		if (i != world.GetPlayerIndex() && world.GetRobot(i).IsAlive()) {
			bot_controller_.TakeTurn(world, i);
		}
	}
	world.SpawnFactoryEnemies();
	world.EndTurn();
}
