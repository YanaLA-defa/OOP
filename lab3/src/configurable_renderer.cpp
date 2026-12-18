#include "configurable_renderer.h"

ConfigurableRenderer::ConfigurableRenderer(const std::string& theme_path)
	: ConsoleRenderer(RenderTheme()) {
	LoadTheme(theme_path);
}
