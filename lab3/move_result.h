#pragma once

enum class MoveResult {
	kMoved,
	kInteracted,
	kInvalidDirection,
	kRobotDestroyed,
	kSlowed,
	kOutOfField,
	kImpassable,
	kBlockedByFactory,
	kNotEnoughMovePoints
};
