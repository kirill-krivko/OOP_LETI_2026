#include "player_controller.h"

PlayerController::PlayerController(ConsoleView& view) : view_(view) {}

PlayerController::Command PlayerController::ReadCommand() {
	while (true) {
		switch (view_.ReadKey()) {
			case 'w':
				return Command::kUp;
			case 's':
				return Command::kDown;
			case 'a':
				return Command::kLeft;
			case 'd':
				return Command::kRight;
			case 'W':
				return Command::kStepUp;
			case 'S':
				return Command::kStepDown;
			case 'A':
				return Command::kStepLeft;
			case 'D':
				return Command::kStepRight;
			case ' ':
				return Command::kSkip;
			case 'q':
				return Command::kQuit;
			default:
				break;
		}
	}
}
