#pragma once

#include <map>
#include <optional>
#include <string>
#include <vector>

#include "command.h"

class KeyBindings {
public:
	KeyBindings();

	void LoadFromFile(const std::string& path);

	std::optional<Command> FindCommand(char key) const;
	std::vector<std::string> Describe() const;

private:
	void ParseLine(const std::string& line, std::map<Command, char>& loaded,
				   std::map<char, Command>& used_keys) const;
	std::optional<Command> FindCommandByName(const std::string& name) const;
	char ParseKey(const std::string& key_text, const std::string& command_name) const;
	std::string DescribeKey(char key) const;

	std::map<Command, char> keys_;
};
