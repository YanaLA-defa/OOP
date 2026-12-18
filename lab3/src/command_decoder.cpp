#include "command_decoder.h"

std::optional<int> CommandDecoder::GetSelectIndex(Command command) const {
	switch (command) {
		case Command::kSelect1:
			return 0;
		case Command::kSelect2:
			return 1;
		case Command::kSelect3:
			return 2;
		case Command::kSelect4:
			return 3;
		default:
			return std::nullopt;
	}
}

bool CommandDecoder::GetDirection(Command command, int& delta_x, int& delta_y) const {
	delta_x = 0;
	delta_y = 0;
	switch (command) {
		case Command::kMoveUp:
			delta_y = -1;
			return true;
		case Command::kMoveDown:
			delta_y = 1;
			return true;
		case Command::kMoveLeft:
			delta_x = -1;
			return true;
		case Command::kMoveRight:
			delta_x = 1;
			return true;
		default:
			return false;
	}
}
