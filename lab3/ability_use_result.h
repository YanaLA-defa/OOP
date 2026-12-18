#pragma once

enum class AbilityUseResult {
	kUsed,
	kNoSuchAbility,
	kWrongAbilityKind,
	kOverloaded,
	kNotEnoughEnergy,
	kInvalidTarget,
	kLimitReached
};
