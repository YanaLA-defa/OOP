#include "infinite_level_provider.h"

bool InfiniteLevelProvider::HasLevel(int level_index) const {
	return level_index >= 0;
}

WorldData InfiniteLevelProvider::CreateLevel(int level_index, const GameSettings& settings) const {
	return generator_.Generate(level_index, settings);
}

GameModeId InfiniteLevelProvider::GetModeId() const {
	return GameModeId::kInfinite;
}
