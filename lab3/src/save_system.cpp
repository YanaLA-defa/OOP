#include "save_system.h"

#include <filesystem>
#include <fstream>
#include <sstream>

#include "save_load_error.h"

SaveSystem::SaveSystem(const std::string& path) : path_(path) {}

void SaveSystem::Save(const GameSnapshot& snapshot) const {
	std::string text = serializer_.ToText(snapshot);
	std::filesystem::path target(path_);
	std::filesystem::path temporary(path_ + ".tmp");
	std::error_code error;
	if (!target.parent_path().empty()) {
		std::filesystem::create_directories(target.parent_path(), error);
	}
	{
		std::ofstream file(temporary, std::ios::trunc);
		file << text;
		file.flush();
		if (!file) {
			throw SaveLoadError(SaveFailure::kIoFailure, "не удалось записать файл сохранения");
		}
	}
	std::filesystem::rename(temporary, target, error);
	if (error) {
		std::filesystem::remove(target, error);
		std::filesystem::rename(temporary, target, error);
		if (error) {
			throw SaveLoadError(SaveFailure::kIoFailure, "не удалось заменить файл сохранения");
		}
	}
}

GameSnapshot SaveSystem::Load() const {
	std::ifstream file(path_);
	if (!file) {
		throw SaveLoadError(SaveFailure::kFileMissing, "файл сохранения не найден: " + path_);
	}
	std::ostringstream buffer;
	buffer << file.rdbuf();
	return serializer_.FromText(buffer.str());
}
