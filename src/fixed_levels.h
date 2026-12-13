#ifndef FIXED_LEVELS_H_
#define FIXED_LEVELS_H_

#include "level_builder.h"

class FixedLevels {
public:
	static constexpr int kCount = 3;
	bool HasLevel(int level) const { return level >= 1 && level <= kCount; }
	void Build(BattleState& state, const Robot& player) const {
		builder_.BuildFixed(state, player);
	}

private:
	LevelBuilder builder_;
};

#endif
