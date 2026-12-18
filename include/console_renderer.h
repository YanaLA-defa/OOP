#pragma once

#include <string>
#include <vector>

#include "position.h"
#include "render_mode.h"
#include "renderer.h"

class ConsoleRenderer : public Renderer {
public:
	ConsoleRenderer();

	void Render(const Game& game) override;
	void ShowMessage(const std::string& message) override;
	void CycleMode() override;

private:
	void ClearScreen() const;
	std::string GetCellSymbol(const Game& game, Position position) const;
	std::string GetRememberedSymbol(const Game& game, Position position) const;
	std::string GetRobotSymbol(const Game& game, int robot_index) const;
	std::string GetWallSymbol() const;
	std::string GetModeName() const;
	std::string Colorize(const std::string& symbol, const std::string& color) const;
	void PrintRobotsStatus(const Game& game) const;
	void PrintMessages();

	RenderMode mode_;
	std::vector<std::string> pending_messages_;
};
