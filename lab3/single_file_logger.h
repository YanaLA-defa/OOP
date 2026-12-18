#pragma once

#include <string>

#include "log_file.h"
#include "log_level.h"
#include "log_level_set.h"

class SingleFileLogger {
public:
	SingleFileLogger(const std::string& path, const LogLevelSet& levels);

	void Log(LogLevel level, const std::string& message);
	const LogLevelSet& GetLevels() const;

private:
	LogLevelSet levels_;
	LogFile file_;
};
