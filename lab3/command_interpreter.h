#pragma once

#include <string>
#include <vector>

#include "ability_factory.h"
#include "ability_type.h"
#include "ability_use_result.h"
#include "command.h"
#include "command_decoder.h"
#include "command_outcome.h"
#include "game_settings.h"
#include "interaction_mode.h"
#include "position.h"
#include "result_describer.h"

class GameWorld;
class Robot;

class CommandInterpreter {
public:
	explicit CommandInterpreter(const GameSettings& settings);

	void Reset(GameWorld& world);
	CommandOutcome Handle(Command command, GameWorld& world);

	InteractionMode GetMode() const;
	Position GetCursor() const;
	std::vector<std::string> DescribeMenu(const GameWorld& world) const;

private:
	CommandOutcome HandleChooseStartAbility(Command command, GameWorld& world);
	CommandOutcome HandlePlaying(Command command, GameWorld& world);
	CommandOutcome HandleTargeting(Command command, GameWorld& world);
	CommandOutcome HandleRewardType(Command command);
	CommandOutcome HandleRewardNewAbility(Command command, GameWorld& world);
	CommandOutcome HandleRewardUpgrade(Command command, GameWorld& world);

	CommandOutcome MovePlayer(int delta_x, int delta_y, GameWorld& world);
	CommandOutcome StartAbilityUse(int slot, GameWorld& world);
	CommandOutcome FinishAbilityUse(const std::string& ability_name, AbilityUseResult result,
									GameWorld& world);
	void EnterRewardIfPending(GameWorld& world);
	void PrepareRewardOptions(const Robot& player);
	CommandOutcome Report(const std::string& message) const;
	CommandOutcome ReportError(GameWorld& world, const std::string& message) const;

	std::string DescribeAbilityType(AbilityType type) const;
	std::vector<std::string> DescribeStartMenu() const;
	std::vector<std::string> DescribePlayingMenu(const Robot& player) const;
	std::vector<std::string> DescribeTargetingMenu(const Robot& player) const;
	std::vector<std::string> DescribeNewAbilityMenu() const;
	std::vector<std::string> DescribeUpgradeMenu(const Robot& player) const;

	GameSettings settings_;
	InteractionMode mode_;
	Position cursor_;
	int selected_slot_;
	std::vector<AbilityType> new_ability_options_;
	bool can_upgrade_;
	AbilityFactory ability_factory_;
	CommandDecoder command_decoder_;
	ResultDescriber result_describer_;
};
