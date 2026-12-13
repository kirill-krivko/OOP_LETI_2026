#ifndef BATTLE_STATE_H_
#define BATTLE_STATE_H_

#include <memory>
#include <random>
#include <utility>

#include "field.h"
#include "fog_of_war.h"
#include "inventory.h"

struct BattleState {
	enum class Mode { kFixed, kRandom, kEndless };
	static constexpr int kRandomLevelCount = 3;
	enum class Difficulty { kEasy, kNormal, kHard };
	enum Modifier {
		kOneAbility = 1,
		kRandomStatus = 2,
		kKeepStatuses = 4,
		kNoUpgrades = 8
	};

	explicit BattleState(std::mt19937 engine) : random(std::move(engine)) {}
	BattleState(const BattleState&) = delete;
	BattleState& operator=(const BattleState&) = delete;

	Mode mode = Mode::kFixed;
	Difficulty difficulty = Difficulty::kNormal;
	int modifiers = 0;
	int level = 1;
	int turn = 1;
	bool ability_used = false;
	std::mt19937 random;
	std::unique_ptr<Field> field;
	std::unique_ptr<FogOfWar> fog;
	Inventory inventory;
};

#endif
