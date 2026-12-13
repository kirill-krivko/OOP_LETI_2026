#ifndef PLAYER_CONTROLLER_H_
#define PLAYER_CONTROLLER_H_

#include <map>
#include <string>

class PlayerController {
public:
	enum class Command {
		kUp, kDown, kLeft, kRight,
		kStepUp, kStepDown, kStepLeft, kStepRight,
		kAbility1, kAbility2, kAbility3, kAbility4,
		kConfirm, kCancel, kSwitchView, kInventory, kSkip, kQuit, kSave, kLoad
	};

	explicit PlayerController(const std::string& path);
	Command ReadCommand() const;
	int ReadChoice(int count, bool can_cancel = false) const;
	void Wait() const;
	std::string GetHint() const;
	std::string GetTargetHint() const;
	bool UsesDefaults() const;

private:
	int ParseKey(const std::string& text) const;
	std::string KeyName(int key) const;
	std::string KeyFor(Command command) const;

	std::map<int, Command> bindings_;
	bool uses_defaults_ = true;
};

#endif
