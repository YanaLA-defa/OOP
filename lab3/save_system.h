#pragma once

#include <string>

#include "game_snapshot.h"
#include "snapshot_serializer.h"

class SaveSystem {
public:
	explicit SaveSystem(const std::string& path);

	void Save(const GameSnapshot& snapshot) const;
	GameSnapshot Load() const;

private:
	std::string path_;
	SnapshotSerializer serializer_;
};
