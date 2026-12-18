#pragma once

#include <string>
#include <vector>

#include "game_mode_id.h"
#include "game_settings.h"
#include "level_file_parser.h"
#include "world_data.h"

class FixedLevelProvider {
public:
	explicit FixedLevelProvider(const std::string& file_path);

	bool HasLevel(int level_index) const;
	WorldData CreateLevel(int level_index, const GameSettings& settings) const;
	GameModeId GetModeId() const;

private:
	std::vector<std::string> ReadLevelTexts(const std::string& file_path) const;
	void CheckLevels() const;

	std::vector<std::string> level_texts_;
	LevelFileParser parser_;
};
