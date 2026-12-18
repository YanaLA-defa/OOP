#pragma once

#include <string>

#include "log_file.h"
#include "log_level.h"
#include "log_level_set.h"

class SeparateFilesLogger {
public:
	SeparateFilesLogger(const std::string& info_path, const std::string& error_path,
						const LogLevelSet& levels);

	void Log(LogLevel level, const std::string& message);
	const LogLevelSet& GetLevels() const;

private:
	bool IsError(LogLevel level) const;

	LogLevelSet levels_;
	LogFile info_file_;
	LogFile error_file_;
};
