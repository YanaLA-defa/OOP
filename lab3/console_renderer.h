#pragma once

#include <string>
#include <vector>

#include "game_world.h"
#include "position.h"
#include "render_context.h"
#include "render_mode.h"
#include "render_theme.h"

class ConsoleRenderer {
public:
	explicit ConsoleRenderer(const RenderTheme& theme);
	virtual ~ConsoleRenderer() = default;

	void Render(const GameWorld& world, const RenderContext& context);
	void RenderMenu(const std::string& title, const std::vector<std::string>& items,
					const std::vector<std::string>& controls_lines);
	void ShowNotification(const std::string& text);
	void CycleMode();

protected:
	void LoadTheme(const std::string& path);

private:
	void ClearScreen() const;
	std::string BuildBoard(const GameWorld& world, const RenderContext& context) const;
	ThemeEntity ChooseEntity(const GameWorld& world, Position position) const;
	std::string Paint(const ThemeStyle& style, char symbol) const;
	std::string BuildRobotsTable(const GameWorld& world) const;
	std::string GetModeName() const;
	std::string TakeNotifications();
	std::string BuildControls(const std::vector<std::string>& controls_lines) const;

	RenderTheme theme_;
	RenderMode mode_;
	std::vector<std::string> notifications_;
};
