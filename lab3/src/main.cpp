#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>

#include "application.h"
#include "configurable_renderer.h"
#include "input_system.h"
#include "log_level_set.h"
#include "save_system.h"
#include "separate_files_logger.h"

namespace {
const char* const kControlsPath = "config/controls.cfg";
const char* const kThemePath = "config/visual.cfg";
const char* const kLoggingConfigPath = "config/logging.cfg";
const char* const kLevelsPath = "config/levels.txt";
const char* const kSavePath = "saves/save.txt";
const char* const kInfoLogPath = "logs/game.log";
const char* const kErrorLogPath = "logs/errors.log";
}

int main() {
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	try {
		InputSystem input(kControlsPath);
		ConfigurableRenderer renderer(kThemePath);
		SeparateFilesLogger logger(kInfoLogPath, kErrorLogPath, LogLevelSet(kLoggingConfigPath));
		SaveSystem save_system(kSavePath);
		Application<ConfigurableRenderer, SeparateFilesLogger> application(
			input, renderer, logger, save_system, kLevelsPath);
		application.Run();
	} catch (const std::exception& error) {
		std::cerr << "Программа завершена: " << error.what() << "\n";
		return 1;
	}
	return 0;
}
