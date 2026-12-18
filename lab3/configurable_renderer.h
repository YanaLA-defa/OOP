#pragma once

#include <string>

#include "console_renderer.h"

class ConfigurableRenderer : public ConsoleRenderer {
public:
	explicit ConfigurableRenderer(const std::string& theme_path);
};
