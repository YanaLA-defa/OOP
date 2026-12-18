#include "key_bindings.h"

#include <cctype>
#include <fstream>
#include <stdexcept>

namespace {
struct CommandInfo {
	Command command;
	const char* name;
	const char* description;
	char default_key;
};

const CommandInfo kCommands[] = {
	{Command::kMoveUp, "move_up", "вверх", 'w'},
	{Command::kMoveDown, "move_down", "вниз", 's'},
	{Command::kMoveLeft, "move_left", "влево", 'a'},
	{Command::kMoveRight, "move_right", "вправо", 'd'},
	{Command::kSelect1, "select_1", "пункт 1 / способность 1", '1'},
	{Command::kSelect2, "select_2", "пункт 2 / способность 2", '2'},
	{Command::kSelect3, "select_3", "пункт 3 / способность 3", '3'},
	{Command::kSelect4, "select_4", "пункт 4 / способность 4", '4'},
	{Command::kConfirm, "confirm", "подтвердить цель", 'e'},
	{Command::kCancel, "cancel", "отмена / назад", 'c'},
	{Command::kEndTurn, "end_turn", "закончить ход", 'x'},
	{Command::kCycleRenderMode, "cycle_render_mode", "режим отображения", 'm'},
	{Command::kSave, "save", "сохранить игру", 'k'},
	{Command::kLoad, "load", "загрузить игру", 'l'},
	{Command::kOpenMenu, "open_menu", "выйти в меню", 'p'},
};
}

KeyBindings::KeyBindings() {
	for (const CommandInfo& info : kCommands) {
		keys_[info.command] = info.default_key;
	}
}

void KeyBindings::LoadFromFile(const std::string& path) {
	std::ifstream file(path);
	if (!file) {
		throw std::runtime_error("файл не найден");
	}
	std::map<Command, char> loaded;
	std::map<char, Command> used_keys;
	std::string line;
	while (std::getline(file, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		ParseLine(line, loaded, used_keys);
	}
	for (const CommandInfo& info : kCommands) {
		if (loaded.count(info.command) == 0) {
			throw std::runtime_error(std::string("не назначена клавиша для команды ") + info.name);
		}
	}
	keys_ = loaded;
}

void KeyBindings::ParseLine(const std::string& line, std::map<Command, char>& loaded,
							std::map<char, Command>& used_keys) const {
	if (line.empty() || line[0] == '#') {
		return;
	}
	std::size_t equals = line.find('=');
	if (equals == std::string::npos) {
		throw std::runtime_error("строка без знака «=»: " + line);
	}
	std::string name = line.substr(0, equals);
	std::optional<Command> command = FindCommandByName(name);
	if (!command.has_value()) {
		throw std::runtime_error("неизвестная команда: " + name);
	}
	std::string key_text = line.substr(equals + 1);
	char key = ParseKey(key_text, name);
	if (loaded.count(*command) != 0) {
		throw std::runtime_error("на команду " + name + " назначены разные клавиши");
	}
	if (used_keys.count(key) != 0) {
		throw std::runtime_error("одна клавиша назначена на несколько команд: " + key_text);
	}
	loaded[*command] = key;
	used_keys[key] = *command;
}

std::optional<Command> KeyBindings::FindCommandByName(const std::string& name) const {
	for (const CommandInfo& info : kCommands) {
		if (name == info.name) {
			return info.command;
		}
	}
	return std::nullopt;
}

char KeyBindings::ParseKey(const std::string& key_text, const std::string& command_name) const {
	if (key_text == "space") {
		return ' ';
	}
	if (key_text == "enter") {
		return '\n';
	}
	if (key_text == "tab") {
		return '\t';
	}
	if (key_text.size() != 1) {
		throw std::runtime_error("неверная клавиша для команды " + command_name + ": " + key_text);
	}
	return static_cast<char>(std::tolower(static_cast<unsigned char>(key_text[0])));
}

std::optional<Command> KeyBindings::FindCommand(char key) const {
	char normalized = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
	for (const auto& entry : keys_) {
		if (entry.second == normalized) {
			return entry.first;
		}
	}
	return std::nullopt;
}

std::vector<std::string> KeyBindings::Describe() const {
	std::vector<std::string> lines;
	for (const CommandInfo& info : kCommands) {
		lines.push_back(DescribeKey(keys_.at(info.command)) + " - " + info.description);
	}
	return lines;
}

std::string KeyBindings::DescribeKey(char key) const {
	if (key == ' ') {
		return "space";
	}
	if (key == '\n') {
		return "enter";
	}
	if (key == '\t') {
		return "tab";
	}
	return std::string(1, key);
}
