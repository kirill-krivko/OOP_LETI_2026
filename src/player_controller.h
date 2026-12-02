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
		kSkip,
		kQuit
	};

	explicit PlayerController(ConsoleView& view);

	Command ReadCommand();

private:
	ConsoleView& view_;
};

#endif
