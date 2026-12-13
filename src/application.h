#ifndef APPLICATION_H_
#define APPLICATION_H_

#include <algorithm>
#include <memory>

#include "configured_view.h"
#include "endless_levels.h"
#include "file_log.h"
#include "fixed_levels.h"
#include "game.h"
#include "random_levels.h"

class Application {
public:
	void Run();

private:
	template <class View>
	void Menu(const PlayerController& input);

	void Play(GameUi& ui, const EventLog& log,
	          std::unique_ptr<BattleState> state, bool new_game);

	std::unique_ptr<BattleState> NewGame(GameUi& ui, const EventLog& log) const;
	std::unique_ptr<BattleState> LoadGame(GameUi& ui, const EventLog& log) const;
	void ConfigureLogs(GameUi& ui, unsigned& mask, bool& split) const;

	SaveFile save_{"save.txt"};
};

#endif
