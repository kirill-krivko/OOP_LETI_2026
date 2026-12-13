#include "application.h"

void Application::Run() {
	PlayerController input("config/controls.txt");
	int style = 0;
	{
		ConsoleView view;
		GameUi ui(view, input);
		if (input.UsesDefaults()) ui.Notice("Invalid controls file. Using default keys.");
		style = ui.Choose("Choose display style:", {"Standard", "From config/view.txt"});
	}
	if (style == 0) Menu<ConsoleView>(input);
	if (style == 1) Menu<ConfiguredView>(input);
}

template <class View>
void Application::Menu(const PlayerController& input) {
	View view;
	GameUi ui(view, input);
	FileLog<false> combined;
	FileLog<true> separated;
	unsigned mask = 0;
	bool split = false;
	if (view.UsesDefaults()) ui.Notice("Invalid display file. Using standard display.");
	while (true) {
		const EventLog& log = split ? static_cast<const EventLog&>(separated) : combined;
		int choice = ui.Choose("Robot game",
		                       {"New game", "Load game", "Logging", "Quit"});
		if (choice == 0) {
			auto state = NewGame(ui, log);
			if (state) Play(ui, log, std::move(state), true);
		} else if (choice == 1) {
			auto state = LoadGame(ui, log);
			if (state) Play(ui, log, std::move(state), false);
		} else if (choice == 2) {
			ConfigureLogs(ui, mask, split);
			combined.SetMask(mask);
			separated.SetMask(mask);
		} else {
			log.Write(EventLog::kProgramInfo, "Program closed");
			return;
		}
	}
}

void Application::Play(GameUi& ui, const EventLog& log,
                        std::unique_ptr<BattleState> state, bool new_game) {
	while (state) {
		switch (state->mode) {
			case BattleState::Mode::kFixed:
				state = Game<FixedLevels>(ui, log, save_)
				            .Run(std::move(state), new_game);
				break;
			case BattleState::Mode::kRandom:
				state = Game<RandomLevels<BattleState::kRandomLevelCount>>(ui, log, save_)
				            .Run(std::move(state), new_game);
				break;
			case BattleState::Mode::kEndless:
				state = Game<EndlessLevels>(ui, log, save_)
				            .Run(std::move(state), new_game);
				break;
		}
		new_game = false;
	}
}

std::unique_ptr<BattleState> Application::NewGame(GameUi& ui, const EventLog& log) const {
	int mode = ui.Choose("Choose levels (cancel to go back):",
	                     {"Fixed maps", "Random maps (3 levels)", "Endless"}, true);
	if (mode < 0) return nullptr;
	int difficulty = ui.Choose("Choose difficulty (cancel to go back):",
	                           {"Easy", "Normal", "Hard"}, true);
	if (difficulty < 0) return nullptr;
	auto state = std::make_unique<BattleState>(std::mt19937(std::random_device{}()));
	state->mode = static_cast<BattleState::Mode>(mode);
	state->difficulty = static_cast<BattleState::Difficulty>(difficulty);
	int modifiers[] = {BattleState::kOneAbility, BattleState::kRandomStatus,
	                   BattleState::kKeepStatuses, BattleState::kNoUpgrades};
	std::shuffle(std::begin(modifiers), std::end(modifiers), state->random);
	for (int i = 0; i < difficulty; ++i) state->modifiers |= modifiers[i];
	log.Write(EventLog::kProgramInfo, "New game started, mode " + std::to_string(mode) +
	          ", difficulty " + std::to_string(difficulty));
	return state;
}

std::unique_ptr<BattleState> Application::LoadGame(GameUi& ui, const EventLog& log) const {
	log.Write(EventLog::kProgramInfo, "Load requested in menu");
	try {
		auto state = save_.Read();
		log.Write(EventLog::kProgramInfo, "Game loaded");
		return state;
	} catch (const std::exception& error) {
		log.Write(EventLog::kProgramError, error.what());
		ui.Notice(error.what());
		return nullptr;
	}
}

void Application::ConfigureLogs(GameUi& ui, unsigned& mask, bool& split) const {
	const char* names[] = {"Program information", "Game information", "Program errors", "Game errors"};
	while (true) {
		std::vector<std::string> options;
		for (unsigned i = 0; i < EventLog::kCount; ++i) {
			options.push_back(std::string(names[i]) + ((mask & (1u << i)) ? ": on" : ": off"));
		}
		options.push_back(split ? "Files: info.log and errors.log" : "File: game.log");
		options.push_back("Back");
		int choice = ui.Choose("Logging:", options, true);
		if (choice >= 0 && choice < EventLog::kCount) mask ^= 1u << choice;
		else if (choice == EventLog::kCount) split = !split;
		else return;
	}
}
