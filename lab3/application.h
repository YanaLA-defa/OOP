#pragma once

#include <exception>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "command.h"
#include "command_decoder.h"
#include "difficulty.h"
#include "fixed_level_provider.h"
#include "game.h"
#include "game_exit.h"
#include "game_mode_id.h"
#include "i_game_session.h"
#include "infinite_level_provider.h"
#include "input_system.h"
#include "log_level.h"
#include "random_level_provider.h"
#include "save_load_error.h"
#include "save_system.h"
#include "settings_factory.h"

constexpr int kRandomModeLevelCount = 5;

template <typename RendererT, typename LoggerT>
class Application {
public:
	Application(InputSystem& input, RendererT& renderer, LoggerT& logger, SaveSystem& save_system,
				const std::string& levels_path)
		: input_(input),
		  renderer_(renderer),
		  logger_(logger),
		  save_system_(save_system),
		  levels_path_(levels_path) {}

	void Run() {
		ReportStartupProblems();
		logger_.Log(LogLevel::kProgramInfo, "Запуск программы");
		bool is_running = true;
		while (is_running) {
			int choice = AskChoice(
				"ИГРА С РОБОТАМИ", {"1. Новая игра", "2. Загрузить игру", "3. Выход"}, false);
			if (choice == 0) {
				StartNewGame();
			} else if (choice == 1) {
				LoadFromMenu();
			} else {
				is_running = false;
			}
		}
		logger_.Log(LogLevel::kProgramInfo, "Выход из программы");
	}

private:
	void ReportStartupProblems() {
		renderer_.ShowNotification(input_.TakeNotice());
		const std::string& log_problem = logger_.GetLevels().GetLoadProblem();
		if (!log_problem.empty()) {
			logger_.Log(LogLevel::kProgramError, log_problem);
			renderer_.ShowNotification(log_problem + ". Включены все уровни логирования.");
		}
	}

	int AskChoice(const std::string& title, const std::vector<std::string>& items,
				  bool is_cancel_allowed) {
		std::vector<std::string> lines = items;
		if (is_cancel_allowed) {
			lines.push_back("Отмена - клавиша отмены");
		}
		while (true) {
			renderer_.RenderMenu(title, lines, input_.DescribeControls());
			Command command = input_.ReadCommand();
			std::optional<int> index = command_decoder_.GetSelectIndex(command);
			if (index.has_value() && *index < static_cast<int>(items.size())) {
				return *index;
			}
			if (is_cancel_allowed && command == Command::kCancel) {
				return -1;
			}
		}
	}

	void StartNewGame() {
		const std::vector<GameModeId> modes = {GameModeId::kFixed, GameModeId::kRandom,
											   GameModeId::kInfinite};
		const std::vector<Difficulty> difficulties = {Difficulty::kEasy, Difficulty::kNormal,
													  Difficulty::kHard};
		int mode_index = AskChoice(
			"РЕЖИМ ИГРЫ",
			{"1. Фиксированные уровни (из файла)",
			 "2. Случайные уровни (" + std::to_string(kRandomModeLevelCount) + ")",
			 "3. Бесконечный режим"},
			true);
		if (mode_index < 0) {
			return;
		}
		int difficulty_index =
			AskChoice("СЛОЖНОСТЬ", {"1. Лёгкая", "2. Нормальная", "3. Тяжёлая"}, true);
		if (difficulty_index < 0) {
			return;
		}
		GameSettings settings = settings_factory_.Create(difficulties[difficulty_index]);
		std::shared_ptr<IGameSession> session;
		try {
			session = CreateSession(modes[mode_index], settings);
		} catch (const std::exception& error) {
			std::string text = std::string("Не удалось начать игру: ") + error.what();
			logger_.Log(LogLevel::kProgramError, text);
			renderer_.ShowNotification(text);
			return;
		}
		logger_.Log(LogLevel::kProgramInfo, "Старт новой игры");
		PlaySession(std::move(session));
	}

	void LoadFromMenu() {
		std::shared_ptr<IGameSession> session;
		if (TryLoadSession(session)) {
			PlaySession(std::move(session));
		}
	}

	template <typename Source>
	std::shared_ptr<IGameSession> CreateSession(GameModeId mode, const Source& source) {
		switch (mode) {
			case GameModeId::kFixed:
				return MakeSession(FixedLevelProvider(levels_path_), source);
			case GameModeId::kRandom:
				return MakeSession(RandomLevelProvider<kRandomModeLevelCount>(), source);
			case GameModeId::kInfinite:
				return MakeSession(InfiniteLevelProvider(), source);
		}
		throw std::invalid_argument("Неизвестный режим игры");
	}

	template <typename LevelProvider, typename Source>
	std::shared_ptr<IGameSession> MakeSession(LevelProvider provider, const Source& source) {
		return std::make_shared<Game<LevelProvider, RendererT, LoggerT>>(
			std::move(provider), source, input_, renderer_, logger_, save_system_);
	}

	std::shared_ptr<IGameSession> CreateSnapshotSession() {
		GameSnapshot snapshot = save_system_.Load();
		return CreateSession(snapshot.mode, snapshot);
	}

	bool TryLoadSession(std::shared_ptr<IGameSession>& session) {
		logger_.Log(LogLevel::kProgramInfo, "Попытка загрузки игры");
		std::string reason;
		try {
			session = CreateSnapshotSession();
			logger_.Log(LogLevel::kProgramInfo, "Игра загружена");
			return true;
		} catch (const SaveLoadError& error) {
			reason = error.GetFailure() == SaveFailure::kFileMissing
						 ? std::string("файл сохранения отсутствует")
						 : std::string("файл сохранения некорректен: ") + error.what();
		} catch (const std::exception& error) {
			reason = std::string("данные сохранения не подходят: ") + error.what();
		}
		logger_.Log(LogLevel::kProgramError, "Не удалось загрузить игру: " + reason);
		renderer_.ShowNotification("Не удалось загрузить игру: " + reason + ".");
		return false;
	}

	void PlaySession(std::shared_ptr<IGameSession> session) {
		while (true) {
			switch (session->Run()) {
				case GameExit::kWon:
				case GameExit::kLost:
					logger_.Log(LogLevel::kProgramInfo, "Игровая сессия завершена");
					input_.WaitForAnyKey();
					return;
				case GameExit::kExitToMenu:
					return;
				case GameExit::kLoadRequested: {
					std::shared_ptr<IGameSession> loaded;
					if (TryLoadSession(loaded)) {
						session = std::move(loaded);
					}
					break;
				}
			}
		}
	}

	InputSystem& input_;
	RendererT& renderer_;
	LoggerT& logger_;
	SaveSystem& save_system_;
	std::string levels_path_;
	SettingsFactory settings_factory_;
	CommandDecoder command_decoder_;
};
