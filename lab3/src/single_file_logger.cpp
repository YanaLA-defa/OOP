#include "single_file_logger.h"

SingleFileLogger::SingleFileLogger(const std::string& path, const LogLevelSet& levels)
	: levels_(levels), file_(path) {}

void SingleFileLogger::Log(LogLevel level, const std::string& message) {
	if (levels_.IsEnabled(level)) {
		file_.Write(level, message);
	}
}

const LogLevelSet& SingleFileLogger::GetLevels() const {
	return levels_;
}
