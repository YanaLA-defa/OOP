#include "fixed_level_provider.h"

#include <fstream>
#include <stdexcept>

#include "game_field.h"

FixedLevelProvider::FixedLevelProvider(const std::string& file_path)
	: level_texts_(ReadLevelTexts(file_path)) {
	CheckLevels();
}

std::vector<std::string> FixedLevelProvider::ReadLevelTexts(const std::string& file_path) const {
	std::ifstream file(file_path);
	if (!file) {
		throw std::runtime_error("файл уровней не найден: " + file_path);
	}
	std::vector<std::string> texts;
	std::string line;
	std::string current;
	bool is_inside_level = false;
	while (std::getline(file, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		if (!is_inside_level) {
			is_inside_level = line == "level";
			current.clear();
		} else if (line == "end") {
			texts.push_back(current);
			is_inside_level = false;
		} else {
			current += line + "\n";
		}
	}
	if (is_inside_level) {
		throw std::runtime_error("уровень не завершён строкой end");
	}
	if (texts.empty()) {
		throw std::runtime_error("в файле нет ни одного уровня");
	}
	return texts;
}

void FixedLevelProvider::CheckLevels() const {
	for (std::size_t i = 0; i < level_texts_.size(); ++i) {
		try {
			WorldData world = parser_.Parse(level_texts_[i], 0);
			GameField check(world.width, world.height, world.cells);
		} catch (const std::exception& error) {
			throw std::runtime_error("уровень " + std::to_string(i + 1) + ": " + error.what());
		}
	}
}

bool FixedLevelProvider::HasLevel(int level_index) const {
	return level_index >= 0 && level_index < static_cast<int>(level_texts_.size());
}

WorldData FixedLevelProvider::CreateLevel(int level_index, const GameSettings& settings) const {
	if (!HasLevel(level_index)) {
		throw std::out_of_range("Номер уровня вне допустимых пределов");
	}
	return parser_.Parse(level_texts_[level_index], settings.enemy_rank_bonus);
}

GameModeId FixedLevelProvider::GetModeId() const {
	return GameModeId::kFixed;
}
