#ifndef PLAYER_CONTROLLER_H_
#define PLAYER_CONTROLLER_H_

#include "console_view.h"

class PlayerController {
public:
	enum class Command {
		kUp,
		kDown,
		kLeft,
		kRight,
		kStepUp,
		kStepDown,
		kStepLeft,
		kStepRight,
		kAbility1,
		kAbility2,
		kAbility3,
		kAbility4,
		kConfirm,
		kCancel,
		kSwitchView,
		kInventory,
		kSkip,
		kQuit
	};

	explicit PlayerController(ConsoleView& view);

	Command ReadCommand();
	int ReadChoice(int count, bool can_cancel = false);

private:
	static constexpr int kEscape = 27;

	ConsoleView& view_;
};

#endif
