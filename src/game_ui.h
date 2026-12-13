#ifndef GAME_UI_H_
#define GAME_UI_H_

#include <optional>

#include "ability_target.h"
#include "battle_state.h"
#include "console_view.h"
#include "player_controller.h"

class GameUi {
public:
	GameUi(ConsoleView& view, const PlayerController& input)
	    : view_(view), input_(input) {}

	void Draw(const BattleState& state, const std::string& message);
	PlayerController::Command NextCommand() const;
	int Choose(const std::string& title, const std::vector<std::string>& options,
	           bool can_cancel = false);
	std::optional<AbilityTarget> ChooseTarget(const BattleState& state,
	                                          const Robot& player, int range);
	void NextView();
	void Notice(const std::string& message);

private:
	ConsoleView& view_;
	const PlayerController& input_;
};

#endif
