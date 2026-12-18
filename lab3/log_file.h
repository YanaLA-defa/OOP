#pragma once

#include <fstream>
#include <string>

#include "log_level.h"

class LogFile {
public:
	explicit LogFile(const std::string& path);

	void Write(LogLevel level, const std::string& message);

private:
	std::string FormatTimestamp() const;
	std::string GetCategoryName(LogLevel level) const;

	std::string path_;
	std::ofstream stream_;
};
