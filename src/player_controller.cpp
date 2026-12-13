#include "player_controller.h"

#include <fstream>
#include <map>
#include <set>
#include <ncurses.h>

PlayerController::PlayerController(const std::string& path) {
	using C = Command;
	const std::map<std::string, std::pair<C, int>> defaults = {
		{"up", {C::kUp, 'w'}}, {"down", {C::kDown, 's'}},
		{"left", {C::kLeft, 'a'}}, {"right", {C::kRight, 'd'}},
		{"step_up", {C::kStepUp, 'W'}}, {"step_down", {C::kStepDown, 'S'}},
		{"step_left", {C::kStepLeft, 'A'}}, {"step_right", {C::kStepRight, 'D'}},
		{"ability1", {C::kAbility1, '1'}}, {"ability2", {C::kAbility2, '2'}},
		{"ability3", {C::kAbility3, '3'}}, {"ability4", {C::kAbility4, '4'}},
		{"confirm", {C::kConfirm, '\n'}}, {"cancel", {C::kCancel, 27}},
		{"view", {C::kSwitchView, 'v'}}, {"inventory", {C::kInventory, 'e'}},
		{"skip", {C::kSkip, ' '}}, {"menu", {C::kQuit, 'q'}},
		{"save", {C::kSave, 'p'}}, {"load", {C::kLoad, 'l'}}
	};
	for (const auto& entry : defaults) {
		bindings_.emplace(entry.second.second, entry.second.first);
	}

	std::ifstream input(path);
	std::map<int, Command> custom;
	std::set<Command> assigned;
	std::string name;
	std::string key_name;
	while (input >> name) {
		auto command = defaults.find(name);
		if (!(input >> key_name) || command == defaults.end()) {
			return;
		}
		int key = ParseKey(key_name);
		bool menu_digit = command->second.first == C::kCancel && key >= '1' && key <= '9';
		if (key < 0 || menu_digit || !assigned.insert(command->second.first).second ||
		    !custom.emplace(key, command->second.first).second) {
			return;
		}
	}
	if (input.eof() && custom.size() == defaults.size()) {
		bindings_.swap(custom);
		uses_defaults_ = false;
	}
}

int PlayerController::ParseKey(const std::string& text) const {
	if (text == "Enter") return '\n';
	if (text == "Esc") return 27;
	if (text == "Space") return ' ';
	return text.size() == 1 && text[0] >= 33 && text[0] <= 126 ? text[0] : -1;
}

std::string PlayerController::KeyName(int key) const {
	if (key == '\n') return "Enter";
	if (key == 27) return "Esc";
	if (key == ' ') return "Space";
	return std::string(1, static_cast<char>(key));
}

std::string PlayerController::KeyFor(Command command) const {
	for (const auto& binding : bindings_) {
		if (binding.second == command) return KeyName(binding.first);
	}
	return "";
}

std::string PlayerController::GetHint() const {
	return KeyFor(Command::kAbility1) + "/" + KeyFor(Command::kAbility2) + "/" +
	    KeyFor(Command::kAbility3) + "/" + KeyFor(Command::kAbility4) + " ability  " +
	    KeyFor(Command::kUp) + KeyFor(Command::kDown) + KeyFor(Command::kLeft)
	    + KeyFor(Command::kRight) + " move  " + KeyFor(Command::kInventory) +
	    " items  " + KeyFor(Command::kSwitchView) + " view  " +
	    KeyFor(Command::kSkip) + " skip  " + KeyFor(Command::kSave) + " save  " +
	    KeyFor(Command::kLoad) + " load  " + KeyFor(Command::kQuit) + " menu";
}

std::string PlayerController::GetTargetHint() const {
	return "Target: move keys, " + KeyFor(Command::kConfirm) + " use, " +
	    KeyFor(Command::kCancel) + " cancel";
}

bool PlayerController::UsesDefaults() const { return uses_defaults_; }

PlayerController::Command PlayerController::ReadCommand() const {
	while (true) {
		int key = getch();
		auto binding = bindings_.find(key == '\r' ? '\n' : key);
		if (binding != bindings_.end()) return binding->second;
		if (key == ERR) return Command::kQuit;
	}
}

int PlayerController::ReadChoice(int count, bool can_cancel) const {
	while (true) {
		int key = getch();
		auto binding = bindings_.find(key == '\r' ? '\n' : key);
		bool cancel = binding != bindings_.end() && binding->second == Command::kCancel;
		if (key == ERR || (can_cancel && cancel)) {
			return -1;
		}
		int choice = key - '1';
		if (choice >= 0 && choice < count) return choice;
	}
}

void PlayerController::Wait() const { getch(); }
