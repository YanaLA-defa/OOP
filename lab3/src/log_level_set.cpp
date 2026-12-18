#include "log_level_set.h"

#include <fstream>
#include <map>
#include <stdexcept>

namespace {
const std::size_t kLevelsCount = 4;
}

LogLevelSet::LogLevelSet() {
	for (bool& enabled : enabled_) {
		enabled = true;
	}
}

LogLevelSet::LogLevelSet(const std::string& config_path) : LogLevelSet() {
	std::ifstream file(config_path);
	if (!file) {
		return;
	}
	try {
		Parse(config_path);
	} catch (const std::exception& error) {
		for (bool& enabled : enabled_) {
			enabled = true;
		}
		load_problem_ = std::string("файл настроек логирования некорректен: ") + error.what();
	}
}

void LogLevelSet::Parse(const std::string& config_path) {
	std::ifstream file(config_path);
	std::map<LogLevel, bool> values;
	std::string line;
	while (std::getline(file, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		ParseLine(line, values);
	}
	if (values.size() != kLevelsCount) {
		throw std::runtime_error("указаны не все уровни логирования");
	}
	for (const auto& entry : values) {
		enabled_[static_cast<int>(entry.first)] = entry.second;
	}
}

void LogLevelSet::ParseLine(const std::string& line, std::map<LogLevel, bool>& values) const {
	const std::map<std::string, LogLevel> names = {{"program_info", LogLevel::kProgramInfo},
												   {"game_info", LogLevel::kGameInfo},
												   {"program_error", LogLevel::kProgramError},
												   {"game_error", LogLevel::kGameError}};
	if (line.empty() || line[0] == '#') {
		return;
	}
	std::size_t equals = line.find('=');
	if (equals == std::string::npos) {
		throw std::runtime_error("строка без знака «=»: " + line);
	}
	auto found = names.find(line.substr(0, equals));
	std::string value = line.substr(equals + 1);
	if (found == names.end() || (value != "0" && value != "1")) {
		throw std::runtime_error("неверная строка: " + line);
	}
	if (values.count(found->second) != 0) {
		throw std::runtime_error("уровень указан дважды: " + line);
	}
	values[found->second] = value == "1";
}

bool LogLevelSet::IsEnabled(LogLevel level) const {
	return enabled_[static_cast<int>(level)];
}

const std::string& LogLevelSet::GetLoadProblem() const {
	return load_problem_;
}
