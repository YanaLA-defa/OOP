#include "player_controller.h"

#include <stdexcept>
#include <utility>

#include "game.h"

PlayerController::PlayerController(ConsoleInput* input) : input_(input) {
	if (input == nullptr) {
		throw std::invalid_argument("Input must not be null");
	}
}

AbilityType PlayerController::ChooseStartAbility() {
	std::vector<std::unique_ptr<IAbility>> options;
	for (AbilityType type : ability_factory_.GetAllTypes()) {
		options.push_back(ability_factory_.Create(type));
	}
	int index = input_->AskAbilityIndex(GetPointers(options),
										"Выберите начальную способность:", false);
	return options[index]->GetType();
}

void PlayerController::TakeTurn(Game& game) {
	while (!game.CheckWin() && !game.CheckLose()) {
		switch (input_->AskPlayerAction()) {
			case PlayerAction::kMove:
				HandleMove(game);
				break;
			case PlayerAction::kUseAbility:
				HandleAbilityUse(game);
				break;
			case PlayerAction::kChangeRenderMode:
				game.CycleRenderMode();
				break;
			case PlayerAction::kEndTurn:
				return;
		}
		HandleLevelUp(game);
		game.Render();
	}
}

void PlayerController::HandleMove(Game& game) {
	int delta_x = 0;
	int delta_y = 0;
	if (!input_->AskDirection(delta_x, delta_y)) {
		game.ShowMessage("Неверное направление.");
		return;
	}
	if (game.MoveRobot(game.GetPlayerIndex(), delta_x, delta_y) == MoveResult::kBlocked) {
		game.ShowMessage("Туда пройти нельзя.");
	}
}

void PlayerController::HandleAbilityUse(Game& game) {
	Robot& player = game.GetRobotRef(game.GetPlayerIndex());
	std::vector<IAbility*> abilities = player.GetAbilities();
	if (abilities.empty()) {
		game.ShowMessage("У вас нет способностей.");
		return;
	}
	int index = input_->AskAbilityIndex(abilities, "Доступные способности:", true);
	if (index < 0) {
		return;
	}
	Position target_position = player.GetPosition();
	if (abilities[index]->NeedsTarget() && !input_->AskTargetPosition(target_position)) {
		game.ShowMessage("Неверные координаты.");
		return;
	}
	if (!player.UseAbility(game, index, target_position)) {
		game.ShowMessage("Способность не сработала (перегрузка, мало энергии или неверная цель).");
	}
}

void PlayerController::HandleLevelUp(Game& game) {
	Robot& player = game.GetRobotRef(game.GetPlayerIndex());
	while (player.HasPendingLevelUp()) {
		ApplyLevelUpReward(game, player);
		player.ConsumeLevelUp();
	}
}

// Игрок выбирает: получить ещё одну способность (если не все получены) или улучшить имеющуюся.
void PlayerController::ApplyLevelUpReward(Game& game, Robot& player) {
	std::vector<std::unique_ptr<IAbility>> new_abilities = CreateMissingAbilities(player);
	bool can_add = !new_abilities.empty();
	bool can_upgrade = !player.GetAbilities().empty();
	if (!can_add && !can_upgrade) {
		return;
	}
	game.ShowMessage("Ранг повышен!");
	LevelUpReward reward = can_add ? LevelUpReward::kNewAbility : LevelUpReward::kUpgradeAbility;
	if (can_add && can_upgrade) {
		reward = input_->AskLevelUpReward();
	}
	if (reward == LevelUpReward::kNewAbility) {
		AddNewAbility(game, player, new_abilities);
	} else {
		UpgradeAbility(game, player);
	}
}

void PlayerController::AddNewAbility(Game& game, Robot& player,
									 std::vector<std::unique_ptr<IAbility>>& new_abilities) {
	int index = input_->AskAbilityIndex(GetPointers(new_abilities),
										"Выберите новую способность:", false);
	game.ShowMessage("Получена способность: " + new_abilities[index]->GetName());
	player.AddAbility(std::move(new_abilities[index]));
}

void PlayerController::UpgradeAbility(Game& game, Robot& player) {
	std::vector<IAbility*> abilities = player.GetAbilities();
	int index = input_->AskAbilityIndex(abilities, "Выберите способность для улучшения:", false);
	abilities[index]->Upgrade();
	game.ShowMessage("Способность улучшена: " + abilities[index]->GetName());
}

std::vector<std::unique_ptr<IAbility>> PlayerController::CreateMissingAbilities(
	const Robot& player) const {
	std::vector<std::unique_ptr<IAbility>> missing;
	for (AbilityType type : ability_factory_.GetAllTypes()) {
		if (!player.HasAbility(type)) {
			missing.push_back(ability_factory_.Create(type));
		}
	}
	return missing;
}

std::vector<IAbility*> PlayerController::GetPointers(
	const std::vector<std::unique_ptr<IAbility>>& abilities) const {
	std::vector<IAbility*> pointers;
	for (const auto& ability : abilities) {
		pointers.push_back(ability.get());
	}
	return pointers;
}
