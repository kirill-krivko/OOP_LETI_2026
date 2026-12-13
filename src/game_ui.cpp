#include "game_ui.h"

void GameUi::Draw(const BattleState& state, const std::string& message) {
	view_.Draw(*state.field, *state.fog, state.inventory, state.turn,
	           state.level, input_.GetHint());
	view_.ShowMessage(message);
}

PlayerController::Command GameUi::NextCommand() const {
	return input_.ReadCommand();
}

int GameUi::Choose(const std::string& title,
                   const std::vector<std::string>& options, bool can_cancel) {
	view_.ShowMenu(title, options);
	return input_.ReadChoice(static_cast<int>(options.size()), can_cancel);
}

std::optional<AbilityTarget> GameUi::ChooseTarget(const BattleState& state,
                                                   const Robot& player, int range) {
	using Command = PlayerController::Command;
	AbilityTarget target{player.GetX(), player.GetY()};
	while (true) {
		Draw(state, input_.GetTargetHint());
		view_.DrawCursor(target.x, target.y);
		AbilityTarget next = target;
		switch (NextCommand()) {
			case Command::kConfirm: return target;
			case Command::kCancel:
			case Command::kQuit: return std::nullopt;
			case Command::kUp:
			case Command::kStepUp: --next.y; break;
			case Command::kDown:
			case Command::kStepDown: ++next.y; break;
			case Command::kLeft:
			case Command::kStepLeft: --next.x; break;
			case Command::kRight:
			case Command::kStepRight: ++next.x; break;
			default: break;
		}
		if (state.field->Contains(next.x, next.y) &&
		    player.IsInRange(next.x, next.y, range)) {
			target = next;
		}
	}
}

void GameUi::NextView() { view_.NextMode(); }

void GameUi::Notice(const std::string& message) {
	view_.ShowMenu(message, {});
	input_.Wait();
}
