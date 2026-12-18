#include "separate_files_logger.h"

SeparateFilesLogger::SeparateFilesLogger(const std::string& info_path,
										 const std::string& error_path, const LogLevelSet& levels)
	: levels_(levels), info_file_(info_path), error_file_(error_path) {}

void SeparateFilesLogger::Log(LogLevel level, const std::string& message) {
	if (!levels_.IsEnabled(level)) {
		return;
	}
	if (IsError(level)) {
		error_file_.Write(level, message);
	} else {
		info_file_.Write(level, message);
	}
}

const LogLevelSet& SeparateFilesLogger::GetLevels() const {
	return levels_;
}

bool SeparateFilesLogger::IsError(LogLevel level) const {
	return level == LogLevel::kProgramError || level == LogLevel::kGameError;
}
