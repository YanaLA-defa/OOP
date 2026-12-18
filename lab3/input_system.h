#pragma once

#include <string>
#include <vector>

#include "command.h"
#include "key_bindings.h"
#include "key_reader.h"

class InputSystem {
public:
	explicit InputSystem(const std::string& controls_path);

	Command ReadCommand() const;
	void WaitForAnyKey() const;

	std::string TakeNotice();
	std::vector<std::string> DescribeControls() const;

private:
	KeyReader key_reader_;
	KeyBindings bindings_;
	std::string notice_;
};
