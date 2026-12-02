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
			case '1':
				return Command::kAbility1;
			case '2':
				return Command::kAbility2;
			case '3':
				return Command::kAbility3;
			case '4':
				return Command::kAbility4;
			case '\n':
			case '\r':
				return Command::kConfirm;
			case kEscape:
				return Command::kCancel;
			case 'v':
				return Command::kSwitchView;
			case 'e':
				return Command::kInventory;
			case ' ':
				return Command::kSkip;
			case 'q':
				return Command::kQuit;
			default:
				break;
		}
	}
}

int PlayerController::ReadChoice(int count, bool can_cancel) {
	while (true) {
		int key = view_.ReadKey();
		if (can_cancel && key == kEscape) {
			return -1;
		}
		int choice = key - '1';
		if (choice >= 0 && choice < count) {
			return choice;
		}
	}
}
