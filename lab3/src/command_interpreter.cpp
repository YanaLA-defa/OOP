#include "command_interpreter.h"

#include "game_world.h"
#include "robot.h"

CommandInterpreter::CommandInterpreter(const GameSettings& settings)
	: settings_(settings),
	  mode_(InteractionMode::kPlaying),
	  cursor_(0, 0),
	  selected_slot_(0),
	  can_upgrade_(false) {}

void CommandInterpreter::Reset(GameWorld& world) {
	Robot& player = world.GetRobotRef(world.GetPlayerIndex());
	mode_ = InteractionMode::kPlaying;
	if (player.GetAbilityCount() == 0) {
		mode_ = InteractionMode::kChooseStartAbility;
		return;
	}
	EnterRewardIfPending(world);
}

InteractionMode CommandInterpreter::GetMode() const { return mode_; }
Position CommandInterpreter::GetCursor() const { return cursor_; }

CommandOutcome CommandInterpreter::Handle(Command command, GameWorld& world) {
	switch (command) {
		case Command::kSave:
			return CommandOutcome{OutcomeKind::kSave, ""};
		case Command::kLoad:
			return CommandOutcome{OutcomeKind::kLoad, ""};
		case Command::kOpenMenu:
			return CommandOutcome{OutcomeKind::kExitToMenu, ""};
		case Command::kCycleRenderMode:
			return CommandOutcome{OutcomeKind::kCycleRenderMode, ""};
		default:
			break;
	}
	switch (mode_) {
		case InteractionMode::kChooseStartAbility:
			return HandleChooseStartAbility(command, world);
		case InteractionMode::kPlaying:
			return HandlePlaying(command, world);
		case InteractionMode::kTargeting:
			return HandleTargeting(command, world);
		case InteractionMode::kRewardType:
			return HandleRewardType(command);
		case InteractionMode::kRewardNewAbility:
			return HandleRewardNewAbility(command, world);
		case InteractionMode::kRewardUpgrade:
			return HandleRewardUpgrade(command, world);
	}
	return Report("");
}

CommandOutcome CommandInterpreter::HandleChooseStartAbility(Command command, GameWorld& world) {
	std::vector<AbilityType> types = ability_factory_.GetAllTypes();
	std::optional<int> slot = command_decoder_.GetSelectIndex(command);
	if (!slot.has_value() || *slot >= static_cast<int>(types.size())) {
		return Report("");
	}
	std::shared_ptr<IAbility> ability = ability_factory_.Create(types[*slot]);
	world.RecordEvent(LogLevel::kGameInfo,
					  "Игрок выбрал начальную способность: " + ability->GetName());
	world.GetRobotRef(world.GetPlayerIndex()).AddAbility(ability);
	mode_ = InteractionMode::kPlaying;
	return Report("Начальная способность выбрана: " + ability->GetName());
}

CommandOutcome CommandInterpreter::HandlePlaying(Command command, GameWorld& world) {
	int delta_x = 0;
	int delta_y = 0;
	if (command_decoder_.GetDirection(command, delta_x, delta_y)) {
		return MovePlayer(delta_x, delta_y, world);
	}
	std::optional<int> slot = command_decoder_.GetSelectIndex(command);
	if (slot.has_value()) {
		return StartAbilityUse(*slot, world);
	}
	if (command == Command::kEndTurn) {
		world.RecordEvent(LogLevel::kGameInfo, "Игрок закончил ход");
		return CommandOutcome{OutcomeKind::kEndTurn, ""};
	}
	return Report("");
}

CommandOutcome CommandInterpreter::MovePlayer(int delta_x, int delta_y, GameWorld& world) {
	MoveResult result = world.MoveRobot(world.GetPlayerIndex(), delta_x, delta_y);
	CommandOutcome outcome = Report("");
	if (result != MoveResult::kMoved && result != MoveResult::kInteracted) {
		outcome.message = "Ход невозможен: " + result_describer_.Describe(result);
	}
	EnterRewardIfPending(world);
	return outcome;
}

CommandOutcome CommandInterpreter::StartAbilityUse(int slot, GameWorld& world) {
	Robot& player = world.GetRobotRef(world.GetPlayerIndex());
	if (slot >= player.GetAbilityCount()) {
		return ReportError(world,
						   "Игрок: способности с номером " + std::to_string(slot + 1) + " нет");
	}
	if (world.IsPlayerAbilityLimitReached()) {
		return ReportError(
			world, "Игрок: " + result_describer_.Describe(AbilityUseResult::kLimitReached));
	}
	if (player.IsAbilityTargeted(slot)) {
		mode_ = InteractionMode::kTargeting;
		selected_slot_ = slot;
		cursor_ = player.GetPosition();
		return Report("Выберите цель курсором и подтвердите.");
	}
	std::string name = player.GetAbility(slot).GetName();
	return FinishAbilityUse(name, player.UseSelfAbility(world, slot), world);
}

CommandOutcome CommandInterpreter::HandleTargeting(Command command, GameWorld& world) {
	int delta_x = 0;
	int delta_y = 0;
	if (command_decoder_.GetDirection(command, delta_x, delta_y)) {
		Position moved = cursor_.Shifted(delta_x, delta_y);
		if (world.IsInsideField(moved)) {
			cursor_ = moved;
		}
		return Report("");
	}
	if (command == Command::kCancel) {
		mode_ = InteractionMode::kPlaying;
		return Report("Выбор цели отменён.");
	}
	if (command == Command::kConfirm) {
		Robot& player = world.GetRobotRef(world.GetPlayerIndex());
		std::string name = player.GetAbility(selected_slot_).GetName();
		mode_ = InteractionMode::kPlaying;
		return FinishAbilityUse(
			name, player.UseTargetedAbility(world, selected_slot_, cursor_), world);
	}
	return Report("");
}

CommandOutcome CommandInterpreter::FinishAbilityUse(const std::string& ability_name,
													AbilityUseResult result, GameWorld& world) {
	if (result != AbilityUseResult::kUsed) {
		return ReportError(world, "Игрок: способность «" + ability_name + "» не сработала (" +
									  result_describer_.Describe(result) + ")");
	}
	world.CountPlayerAbilityUse();
	world.RecordEvent(LogLevel::kGameInfo, "Игрок применил способность: " + ability_name);
	EnterRewardIfPending(world);
	return Report("Применена способность: " + ability_name);
}

CommandOutcome CommandInterpreter::HandleRewardType(Command command) {
	std::optional<int> slot = command_decoder_.GetSelectIndex(command);
	if (slot == 0 && !new_ability_options_.empty()) {
		mode_ = InteractionMode::kRewardNewAbility;
	} else if (slot == 1 && can_upgrade_) {
		mode_ = InteractionMode::kRewardUpgrade;
	}
	return Report("");
}

CommandOutcome CommandInterpreter::HandleRewardNewAbility(Command command, GameWorld& world) {
	if (command == Command::kCancel && can_upgrade_) {
		mode_ = InteractionMode::kRewardType;
		return Report("");
	}
	std::optional<int> slot = command_decoder_.GetSelectIndex(command);
	if (!slot.has_value() || *slot >= static_cast<int>(new_ability_options_.size())) {
		return Report("");
	}
	Robot& player = world.GetRobotRef(world.GetPlayerIndex());
	std::shared_ptr<IAbility> ability = ability_factory_.Create(new_ability_options_[*slot]);
	player.AddAbility(ability);
	player.ConsumeLevelUp();
	world.RecordEvent(LogLevel::kGameInfo,
					  "Игрок получил новую способность: " + ability->GetName());
	mode_ = InteractionMode::kPlaying;
	EnterRewardIfPending(world);
	return Report("Получена способность: " + ability->GetName());
}

CommandOutcome CommandInterpreter::HandleRewardUpgrade(Command command, GameWorld& world) {
	if (command == Command::kCancel && !new_ability_options_.empty()) {
		mode_ = InteractionMode::kRewardType;
		return Report("");
	}
	Robot& player = world.GetRobotRef(world.GetPlayerIndex());
	std::optional<int> slot = command_decoder_.GetSelectIndex(command);
	if (!slot.has_value() || *slot >= player.GetAbilityCount()) {
		return Report("");
	}
	player.UpgradeAbility(*slot);
	player.ConsumeLevelUp();
	std::string name = player.GetAbility(*slot).GetName();
	world.RecordEvent(LogLevel::kGameInfo, "Игрок улучшил способность: " + name);
	mode_ = InteractionMode::kPlaying;
	EnterRewardIfPending(world);
	return Report("Способность улучшена: " + name);
}

void CommandInterpreter::EnterRewardIfPending(GameWorld& world) {
	Robot& player = world.GetRobotRef(world.GetPlayerIndex());
	while (player.HasPendingLevelUp()) {
		PrepareRewardOptions(player);
		bool can_add = !new_ability_options_.empty();
		if (!can_add && !can_upgrade_) {
			player.ConsumeLevelUp();
			continue;
		}
		world.RecordEvent(LogLevel::kGameInfo,
						  "Игрок повысил ранг до " + std::to_string(player.GetRank()) +
							  ", ожидается выбор награды");
		if (can_add && can_upgrade_) {
			mode_ = InteractionMode::kRewardType;
		} else {
			mode_ = can_add ? InteractionMode::kRewardNewAbility : InteractionMode::kRewardUpgrade;
		}
		return;
	}
}

void CommandInterpreter::PrepareRewardOptions(const Robot& player) {
	new_ability_options_.clear();
	for (AbilityType type : ability_factory_.GetAllTypes()) {
		if (!player.HasAbility(type)) {
			new_ability_options_.push_back(type);
		}
	}
	can_upgrade_ = !settings_.forbid_ability_upgrades && player.GetAbilityCount() > 0;
}

std::vector<std::string> CommandInterpreter::DescribeMenu(const GameWorld& world) const {
	const Robot& player = world.GetRobot(world.GetPlayerIndex());
	switch (mode_) {
		case InteractionMode::kChooseStartAbility:
			return DescribeStartMenu();
		case InteractionMode::kPlaying:
			return DescribePlayingMenu(player);
		case InteractionMode::kTargeting:
			return DescribeTargetingMenu(player);
		case InteractionMode::kRewardType:
			return {"ПОВЫШЕНИЕ РАНГА! Выберите награду:", "1. Получить новую способность",
					"2. Улучшить имеющуюся способность"};
		case InteractionMode::kRewardNewAbility:
			return DescribeNewAbilityMenu();
		case InteractionMode::kRewardUpgrade:
			return DescribeUpgradeMenu(player);
	}
	return {};
}

std::vector<std::string> CommandInterpreter::DescribeStartMenu() const {
	std::vector<std::string> lines = {"Выберите начальную способность:"};
	int number = 1;
	for (AbilityType type : ability_factory_.GetAllTypes()) {
		lines.push_back(std::to_string(number++) + ". " + DescribeAbilityType(type));
	}
	return lines;
}

std::vector<std::string> CommandInterpreter::DescribePlayingMenu(const Robot& player) const {
	std::vector<std::string> lines = {"Способности:"};
	for (int slot = 0; slot < player.GetAbilityCount(); ++slot) {
		const IAbility& ability = player.GetAbility(slot);
		lines.push_back(std::to_string(slot + 1) + ". " + ability.GetName() +
						" (энергия: " + std::to_string(ability.GetEnergyCost()) + ")" +
						(player.IsAbilityTargeted(slot) ? " [цель]" : ""));
	}
	return lines;
}

std::vector<std::string> CommandInterpreter::DescribeTargetingMenu(const Robot& player) const {
	return {"Выбор цели: " + player.GetAbility(selected_slot_).GetName(),
			"Курсор: (" + std::to_string(cursor_.GetX()) + ", " + std::to_string(cursor_.GetY()) +
				")"};
}

std::vector<std::string> CommandInterpreter::DescribeNewAbilityMenu() const {
	std::vector<std::string> lines = {"Выберите новую способность:"};
	int number = 1;
	for (AbilityType type : new_ability_options_) {
		lines.push_back(std::to_string(number++) + ". " + DescribeAbilityType(type));
	}
	return lines;
}

std::vector<std::string> CommandInterpreter::DescribeUpgradeMenu(const Robot& player) const {
	std::vector<std::string> lines = {"Выберите способность для улучшения:"};
	for (int slot = 0; slot < player.GetAbilityCount(); ++slot) {
		lines.push_back(std::to_string(slot + 1) + ". " + player.GetAbility(slot).GetName());
	}
	return lines;
}

std::string CommandInterpreter::DescribeAbilityType(AbilityType type) const {
	std::shared_ptr<IAbility> ability = ability_factory_.Create(type);
	return ability->GetName() + " (энергия: " + std::to_string(ability->GetEnergyCost()) + ")";
}

CommandOutcome CommandInterpreter::Report(const std::string& message) const {
	return CommandOutcome{OutcomeKind::kNothing, message};
}

CommandOutcome CommandInterpreter::ReportError(GameWorld& world, const std::string& message) const {
	world.RecordEvent(LogLevel::kGameError, message);
	return Report(message);
}
