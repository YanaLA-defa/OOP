#include "settings_describer.h"

std::string SettingsDescriber::DescribeDifficulty(const GameSettings& settings) const {
	switch (settings.difficulty) {
		case Difficulty::kEasy:
			return "Лёгкая";
		case Difficulty::kNormal:
			return "Нормальная";
		case Difficulty::kHard:
			return "Тяжёлая";
	}
	return "?";
}

std::vector<std::string> SettingsDescriber::DescribeModifiers(const GameSettings& settings) const {
	std::vector<std::string> lines;
	if (settings.single_ability_use_per_turn) {
		lines.push_back("можно использовать только 1 способность 1 раз за ход");
	}
	if (settings.random_status_each_turn) {
		lines.push_back("каждый ход к игроку применяется случайный статус");
	}
	if (settings.keep_statuses_between_levels) {
		lines.push_back("статусы не снимаются при переходе на следующий уровень");
	}
	if (settings.forbid_ability_upgrades) {
		lines.push_back("нельзя улучшать способности при повышении ранга");
	}
	return lines;
}
