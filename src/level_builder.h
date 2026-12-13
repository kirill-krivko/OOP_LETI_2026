#ifndef LEVEL_BUILDER_H_
#define LEVEL_BUILDER_H_

#include "ability_target.h"
#include "battle_state.h"
#include "ability_factory.h"
#include "status_factory.h"

class LevelBuilder {
public:
	void BuildFixed(BattleState& state, const Robot& player) const;
	void BuildRandom(BattleState& state, const Robot& player) const;

private:
	Robot MakeEnemy(const BattleState& state) const;
	void AddEnemy(BattleState& state, Robot enemy, int x, int y) const;
	void AddFactory(BattleState& state, const Robot& enemy, int x, int y) const;
	void BeginField(BattleState& state, int width, int height) const;
	AbilityTarget FindFree(BattleState& state, int size) const;

	AbilityFactory abilities_;
	StatusFactory statuses_;
};

#endif
