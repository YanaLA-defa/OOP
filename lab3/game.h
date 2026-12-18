#pragma once

#include <exception>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

#include "command.h"
#include "command_interpreter.h"
#include "game_exit.h"
#include "game_snapshot.h"
#include "game_world.h"
#include "i_game_session.h"
#include "input_system.h"
#include "level_builder.h"
#include "render_context.h"
#include "save_system.h"
#include "settings_describer.h"
#include "turn_processor.h"

template <typename LevelProvider, typename RendererT, typename LoggerT>
class Game : public IGameSession {
public:
	Game(LevelProvider provider, const GameSettings& settings, InputSystem& input,
		 RendererT& renderer, LoggerT& logger, SaveSystem& save_system)
		: provider_(std::move(provider)),
		  settings_(settings),
		  level_index_(0),
		  world_(level_builder_.AttachNewPlayer(provider_.CreateLevel(0, settings_)), settings_),
		  interpreter_(settings_),
		  input_(input),
		  renderer_(renderer),
		  logger_(logger),
		  save_system_(save_system) {
		interpreter_.Reset(world_);
	}

	Game(LevelProvider provider, const GameSnapshot& snapshot, InputSystem& input,
		 RendererT& renderer, LoggerT& logger, SaveSystem& save_system)
		: provider_(std::move(provider)),
		  settings_(snapshot.settings),
		  level_index_(snapshot.level_index),
		  world_(snapshot.world, snapshot.settings),
		  interpreter_(settings_),
		  input_(input),
		  renderer_(renderer),
		  logger_(logger),
		  save_system_(save_system) {
		if (snapshot.mode != provider_.GetModeId() || !provider_.HasLevel(level_index_)) {
			throw std::invalid_argument("Сохранение не соответствует режиму игры");
		}
		interpreter_.Reset(world_);
	}

	GameExit Run() override {
		while (true) {
			FlushEvents();
			Present();
			Command command = input_.ReadCommand();
			CommandOutcome outcome = interpreter_.Handle(command, world_);
			message_ = outcome.message;
			world_.UpdateVisibility();

			std::optional<GameExit> exit = ApplyOutcome(outcome);
			if (!exit.has_value()) {
				exit = CheckGameState();
			}
			if (exit.has_value()) {
				return *exit;
			}
		}
	}

private:
	std::optional<GameExit> ApplyOutcome(const CommandOutcome& outcome) {
		switch (outcome.kind) {
			case OutcomeKind::kEndTurn:
				turn_processor_.ProcessAfterPlayerTurn(world_);
				break;
			case OutcomeKind::kSave:
				SaveGame();
				break;
			case OutcomeKind::kLoad:
				logger_.Log(LogLevel::kProgramInfo, "Запрошена загрузка игры во время игры");
				return GameExit::kLoadRequested;
			case OutcomeKind::kExitToMenu:
				FlushEvents();
				logger_.Log(LogLevel::kProgramInfo, "Выход из игры в меню");
				return GameExit::kExitToMenu;
			case OutcomeKind::kCycleRenderMode:
				renderer_.CycleMode();
				break;
			case OutcomeKind::kNothing:
				break;
		}
		return std::nullopt;
	}

	std::optional<GameExit> CheckGameState() {
		if (world_.CheckLose()) {
			Finish("Поражение: робот игрока уничтожен. Нажмите любую клавишу.");
			return GameExit::kLost;
		}
		if (world_.CheckWin()) {
			if (provider_.HasLevel(level_index_ + 1)) {
				AdvanceLevel();
				return std::nullopt;
			}
			Finish("Победа! Все уровни пройдены. Нажмите любую клавишу.");
			return GameExit::kWon;
		}
		return std::nullopt;
	}

	void AdvanceLevel() {
		FlushEvents();
		RobotData player = world_.GetRobot(world_.GetPlayerIndex()).Describe();
		++level_index_;
		WorldData next_level = level_builder_.AttachExistingPlayer(
			provider_.CreateLevel(level_index_, settings_), player, settings_);
		world_ = GameWorld(next_level, settings_);
		interpreter_.Reset(world_);
		message_ = "Уровень пройден! Переход на уровень " + std::to_string(level_index_ + 1) + ".";
		logger_.Log(LogLevel::kGameInfo, "Переход на уровень " + std::to_string(level_index_ + 1));
	}

	void Finish(const std::string& message) {
		FlushEvents();
		message_ = message;
		logger_.Log(LogLevel::kGameInfo, "Игра завершена на уровне " +
											 std::to_string(level_index_ + 1) + ": " + message);
		Present();
	}

	void SaveGame() {
		try {
			save_system_.Save(CreateSnapshot());
			message_ = "Игра сохранена.";
			logger_.Log(LogLevel::kProgramInfo, "Игра сохранена");
		} catch (const std::exception& error) {
			message_ = std::string("Не удалось сохранить игру: ") + error.what();
			logger_.Log(LogLevel::kProgramError, message_);
		}
	}

	GameSnapshot CreateSnapshot() const {
		return GameSnapshot{provider_.GetModeId(), settings_, level_index_, world_.Describe()};
	}

	void FlushEvents() {
		for (const GameEvent& event : world_.TakeEvents()) {
			logger_.Log(event.level, event.text);
		}
	}

	void Present() {
		RenderContext context;
		context.level_number = level_index_ + 1;
		context.difficulty_text = settings_describer_.DescribeDifficulty(settings_);
		context.modifier_lines = settings_describer_.DescribeModifiers(settings_);
		context.mode = interpreter_.GetMode();
		context.cursor = interpreter_.GetCursor();
		context.menu_lines = interpreter_.DescribeMenu(world_);
		context.controls_lines = input_.DescribeControls();
		context.message = message_;
		renderer_.Render(world_, context);
	}

	LevelProvider provider_;
	GameSettings settings_;
	int level_index_;
	LevelBuilder level_builder_;
	GameWorld world_;
	CommandInterpreter interpreter_;
	TurnProcessor turn_processor_;
	SettingsDescriber settings_describer_;
	InputSystem& input_;
	RendererT& renderer_;
	LoggerT& logger_;
	SaveSystem& save_system_;
	std::string message_;
};
