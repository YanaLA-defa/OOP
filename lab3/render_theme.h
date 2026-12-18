#pragma once

#include <optional>
#include <string>
#include <vector>

#include "render_mode.h"
#include "theme_entity.h"
#include "theme_style.h"

class RenderTheme {
public:
	RenderTheme();

	void LoadFromFile(const std::string& path);

	const ThemeStyle& GetStyle(RenderMode mode, ThemeEntity entity) const;

private:
	void FillDefaults();
	void SetStyle(RenderMode mode, ThemeEntity entity, const ThemeStyle& style);
	void ParseLine(const std::string& line, std::vector<bool>& defined);
	std::optional<RenderMode> FindMode(const std::string& name) const;
	std::optional<ThemeEntity> FindEntity(const std::string& name) const;
	std::optional<ThemeColor> FindColor(const std::string& name) const;
	char ParseSymbol(const std::string& text, const std::string& line) const;

	std::vector<ThemeStyle> styles_;
};
