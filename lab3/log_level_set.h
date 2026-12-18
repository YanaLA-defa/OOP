#pragma once

#include <map>
#include <string>

#include "log_level.h"

class LogLevelSet {
public:
	LogLevelSet();
	explicit LogLevelSet(const std::string& config_path);

	bool IsEnabled(LogLevel level) const;
	const std::string& GetLoadProblem() const;

private:
	void Parse(const std::string& config_path);
	void ParseLine(const std::string& line, std::map<LogLevel, bool>& values) const;

	bool enabled_[4];
	std::string load_problem_;
};
