#include "input_system.h"

#include <exception>
#include <utility>

InputSystem::InputSystem(const std::string& controls_path) {
	try {
		bindings_.LoadFromFile(controls_path);
	} catch (const std::exception& error) {
		bindings_ = KeyBindings();
		notice_ = "Файл управления «" + controls_path + "» некорректен (" + error.what() +
				  "). Установлено управление по умолчанию.";
	}
}

Command InputSystem::ReadCommand() const {
	while (true) {
		std::optional<Command> command = bindings_.FindCommand(key_reader_.ReadKey());
		if (command.has_value()) {
			return *command;
		}
	}
}

void InputSystem::WaitForAnyKey() const {
	key_reader_.ReadKey();
}

std::string InputSystem::TakeNotice() {
	return std::exchange(notice_, std::string());
}

std::vector<std::string> InputSystem::DescribeControls() const {
	return bindings_.Describe();
}
