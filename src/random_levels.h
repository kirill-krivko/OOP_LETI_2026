#ifndef RANDOM_LEVELS_H_
#define RANDOM_LEVELS_H_

#include "level_builder.h"

template <int Count>
class RandomLevels {
public:
	static constexpr int kCount = Count;
	bool HasLevel(int level) const { return level >= 1 && level <= kCount; }
	void Build(BattleState& state, const Robot& player) const {
		builder_.BuildRandom(state, player);
	}

private:
	LevelBuilder builder_;
};

#endif
