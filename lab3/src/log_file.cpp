#include "log_file.h"

#include <ctime>
#include <filesystem>

LogFile::LogFile(const std::string& path) : path_(path) {}

void LogFile::Write(LogLevel level, const std::string& message) {
	if (!stream_.is_open()) {
		std::filesystem::path parent = std::filesystem::path(path_).parent_path();
		if (!parent.empty()) {
			std::error_code error;
			std::filesystem::create_directories(parent, error);
		}
		stream_.open(path_, std::ios::app);
		if (!stream_) {
			return;
		}
	}
	stream_ << "[" << FormatTimestamp() << "] [" << GetCategoryName(level) << "] " << message
			<< std::endl;
}

std::string LogFile::FormatTimestamp() const {
	std::time_t now = std::time(nullptr);
	char buffer[32];
	const std::tm* local = std::localtime(&now);
	if (local == nullptr) {
		return "?";
	}
	if (std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local) == 0) {
		return "?";
	}
	return buffer;
}

std::string LogFile::GetCategoryName(LogLevel level) const {
	switch (level) {
		case LogLevel::kProgramInfo:
			return "ПРОГРАММА";
		case LogLevel::kGameInfo:
			return "ИГРА";
		case LogLevel::kProgramError:
			return "ОШИБКА ПРОГРАММЫ";
		case LogLevel::kGameError:
			return "ОШИБКА ИГРЫ";
	}
	return "?";
}
