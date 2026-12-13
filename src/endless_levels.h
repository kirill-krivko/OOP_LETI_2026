#ifndef ENDLESS_LEVELS_H_
#define ENDLESS_LEVELS_H_

#include "level_builder.h"

class EndlessLevels {
public:
	bool HasLevel(int level) const { return level > 0; }
	void Build(BattleState& state, const Robot& player) const {
		builder_.BuildRandom(state, player);
	}

private:
	LevelBuilder builder_;
};

#endif
