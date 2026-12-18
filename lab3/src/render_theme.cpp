#include "render_theme.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {
const int kModesCount = 4;
const int kEntitiesCount = 11;
const char kFirstPrintableSymbol = 32;
const char kLastPrintableSymbol = 126;

struct ModeName {
	const char* name;
	RenderMode mode;
};
struct EntityName {
	const char* name;
	ThemeEntity entity;
	char default_symbol;
	ThemeColor default_color;
};
struct ColorName {
	const char* name;
	ThemeColor color;
};

const ModeName kModes[] = {{"standard", RenderMode::kStandard},
						   {"highlight_enemies", RenderMode::kHighlightEnemies},
						   {"highlight_walls", RenderMode::kHighlightWalls},
						   {"highlight_statuses", RenderMode::kHighlightStatuses}};
const EntityName kEntities[] = {
	{"player", ThemeEntity::kPlayer, 'P', ThemeColor::kGreen},
	{"ally", ThemeEntity::kAlly, 'A', ThemeColor::kCyan},
	{"enemy", ThemeEntity::kEnemy, 'E', ThemeColor::kRed},
	{"wall", ThemeEntity::kWall, '#', ThemeColor::kDefault},
	{"floor", ThemeEntity::kFloor, '.', ThemeColor::kDefault},
	{"hard_floor", ThemeEntity::kHardFloor, '~', ThemeColor::kDefault},
	{"factory", ThemeEntity::kFactory, 'F', ThemeColor::kMagenta},
	{"hidden", ThemeEntity::kHidden, '?', ThemeColor::kDefault},
	{"status_floor", ThemeEntity::kStatusFloor, '.', ThemeColor::kDefault},
	{"status_hard_floor", ThemeEntity::kStatusHardFloor, '~', ThemeColor::kDefault},
	{"cursor", ThemeEntity::kCursor, '<', ThemeColor::kYellow}};
const ColorName kColors[] = {{"default", ThemeColor::kDefault}, {"black", ThemeColor::kBlack},
							 {"red", ThemeColor::kRed},         {"green", ThemeColor::kGreen},
							 {"yellow", ThemeColor::kYellow},   {"blue", ThemeColor::kBlue},
							 {"magenta", ThemeColor::kMagenta}, {"cyan", ThemeColor::kCyan},
							 {"white", ThemeColor::kWhite}};
}

RenderTheme::RenderTheme() : styles_(kModesCount * kEntitiesCount) {
	FillDefaults();
}

void RenderTheme::FillDefaults() {
	for (const ModeName& mode : kModes) {
		for (const EntityName& entity : kEntities) {
			SetStyle(mode.mode, entity.entity,
					 ThemeStyle{entity.default_symbol, entity.default_color, ThemeColor::kDefault});
		}
	}
	SetStyle(RenderMode::kHighlightEnemies, ThemeEntity::kEnemy,
			 ThemeStyle{'E', ThemeColor::kWhite, ThemeColor::kRed});
	SetStyle(RenderMode::kHighlightWalls, ThemeEntity::kWall,
			 ThemeStyle{'#', ThemeColor::kBlack, ThemeColor::kYellow});
	SetStyle(RenderMode::kHighlightStatuses, ThemeEntity::kStatusFloor,
			 ThemeStyle{'.', ThemeColor::kBlack, ThemeColor::kGreen});
	SetStyle(RenderMode::kHighlightStatuses, ThemeEntity::kStatusHardFloor,
			 ThemeStyle{'~', ThemeColor::kBlack, ThemeColor::kGreen});
}

void RenderTheme::SetStyle(RenderMode mode, ThemeEntity entity, const ThemeStyle& style) {
	styles_[static_cast<int>(mode) * kEntitiesCount + static_cast<int>(entity)] = style;
}

const ThemeStyle& RenderTheme::GetStyle(RenderMode mode, ThemeEntity entity) const {
	return styles_[static_cast<int>(mode) * kEntitiesCount + static_cast<int>(entity)];
}

void RenderTheme::LoadFromFile(const std::string& path) {
	std::ifstream file(path);
	if (!file) {
		throw std::runtime_error("файл не найден");
	}
	RenderTheme loaded;
	std::vector<bool> defined(kModesCount * kEntitiesCount, false);
	std::string line;
	while (std::getline(file, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		loaded.ParseLine(line, defined);
	}
	for (bool is_defined : defined) {
		if (!is_defined) {
			throw std::runtime_error("заданы не все пары «режим-сущность»");
		}
	}
	*this = loaded;
}

void RenderTheme::ParseLine(const std::string& line, std::vector<bool>& defined) {
	std::istringstream words(line);
	std::string mode_text;
	if (!(words >> mode_text) || mode_text[0] == '#') {
		return;
	}
	std::string entity_text;
	std::string symbol_text;
	std::string foreground_text;
	std::string background_text;
	std::string extra;
	if (!(words >> entity_text >> symbol_text >> foreground_text >> background_text) ||
		(words >> extra)) {
		throw std::runtime_error("неверная строка: " + line);
	}
	std::optional<RenderMode> mode = FindMode(mode_text);
	std::optional<ThemeEntity> entity = FindEntity(entity_text);
	if (!mode.has_value() || !entity.has_value()) {
		throw std::runtime_error("неизвестный режим или сущность: " + line);
	}
	char symbol = ParseSymbol(symbol_text, line);
	std::optional<ThemeColor> foreground = FindColor(foreground_text);
	std::optional<ThemeColor> background = FindColor(background_text);
	if (!foreground.has_value() || !background.has_value()) {
		throw std::runtime_error("неизвестный цвет: " + line);
	}
	int index = static_cast<int>(*mode) * kEntitiesCount + static_cast<int>(*entity);
	if (defined[index]) {
		throw std::runtime_error("пара «режим-сущность» задана дважды: " + line);
	}
	defined[index] = true;
	SetStyle(*mode, *entity, ThemeStyle{symbol, *foreground, *background});
}

char RenderTheme::ParseSymbol(const std::string& text, const std::string& line) const {
	if (text.size() != 1 || text[0] < kFirstPrintableSymbol || text[0] > kLastPrintableSymbol) {
		throw std::runtime_error("символ должен быть одним печатным ASCII-символом: " + line);
	}
	return text[0];
}

std::optional<RenderMode> RenderTheme::FindMode(const std::string& name) const {
	for (const ModeName& candidate : kModes) {
		if (name == candidate.name) {
			return candidate.mode;
		}
	}
	return std::nullopt;
}

std::optional<ThemeEntity> RenderTheme::FindEntity(const std::string& name) const {
	for (const EntityName& candidate : kEntities) {
		if (name == candidate.name) {
			return candidate.entity;
		}
	}
	return std::nullopt;
}

std::optional<ThemeColor> RenderTheme::FindColor(const std::string& name) const {
	for (const ColorName& candidate : kColors) {
		if (name == candidate.name) {
			return candidate.color;
		}
	}
	return std::nullopt;
}
