#ifndef GAME_H_
#define GAME_H_

#include <exception>

#include "battle.h"
#include "save_file.h"

template <class Levels>
class Game {
public:
	Game(GameUi& ui, const EventLog& log, const SaveFile& save)
	    : ui_(ui), log_(log), save_(save) {}

	std::unique_ptr<BattleState> Run(std::unique_ptr<BattleState> state,
	                                 bool new_game) {
		std::string message;
		try {
			if (new_game) {
				Robot player(Robot::Team::kPlayer, 100, 50, 15, 4, 3);
				levels_.Build(*state, player);
				Battle(ui_, *state, log_).ChooseAbilityReward(
				    *state->field->GetPlayer(), "Choose your starting ability:");
				message = "Modifiers: " + ModifierNames(state->modifiers);
			}
			while (true) {
				Battle::Result result = Battle(ui_, *state, log_).Run(message);
				message.clear();
				switch (result) {
					case Battle::Result::kSave:
						message = Save(*state);
						break;
					case Battle::Result::kLoad: {
						auto loaded = Load(message);
						if (loaded && loaded->mode != state->mode) return loaded;
						if (loaded) state = std::move(loaded);
						break;
					}
					case Battle::Result::kCleared:
						if (!levels_.HasLevel(state->level + 1)) {
							log_.Write(EventLog::kGameInfo, "Game won");
							ui_.Notice("Victory! All levels cleared.");
							return nullptr;
						}
						NextLevel(*state);
						message = "Next level. Modifiers: " + ModifierNames(state->modifiers);
						break;
					case Battle::Result::kLost:
						log_.Write(EventLog::kGameInfo, "Game lost");
						ui_.Notice("Defeat!");
						return nullptr;
					case Battle::Result::kMenu:
						log_.Write(EventLog::kProgramInfo, "Returned to menu");
						return nullptr;
					case Battle::Result::kEndTurn:
						break;
				}
			}
		} catch (const std::exception& error) {
			log_.Write(EventLog::kProgramError, error.what());
			ui_.Notice(error.what());
			return nullptr;
		}
	}

private:
	void NextLevel(BattleState& state) {
		Robot player = *state.field->GetPlayer();
		player.PrepareNextLevel((state.modifiers & BattleState::kKeepStatuses) != 0);
		++state.level;
		levels_.Build(state, player);
		log_.Write(EventLog::kGameInfo, "Entered level " + std::to_string(state.level));
	}

	std::string Save(const BattleState& state) const {
		log_.Write(EventLog::kProgramInfo, "Save requested");
		try {
			save_.Write(state);
			log_.Write(EventLog::kProgramInfo, "Game saved");
			return "Game saved";
		} catch (const std::exception& error) {
			log_.Write(EventLog::kProgramError, error.what());
			return error.what();
		}
	}

	std::unique_ptr<BattleState> Load(std::string& message) const {
		log_.Write(EventLog::kProgramInfo, "Load requested in game");
		try {
			auto state = save_.Read();
			log_.Write(EventLog::kProgramInfo, "Game loaded");
			message = "Game loaded";
			return state;
		} catch (const std::exception& error) {
			log_.Write(EventLog::kProgramError, error.what());
			message = error.what();
			return nullptr;
		}
	}

	std::string ModifierNames(int modifiers) const {
		std::string names;
		if (modifiers & BattleState::kOneAbility) names += "one ability; ";
		if (modifiers & BattleState::kRandomStatus) names += "random status; ";
		if (modifiers & BattleState::kKeepStatuses) names += "keep statuses; ";
		if (modifiers & BattleState::kNoUpgrades) names += "no upgrades; ";
		return names.empty() ? "none" : names;
	}

	GameUi& ui_;
	Levels levels_;
	const EventLog& log_;
	const SaveFile& save_;
};

#endif
