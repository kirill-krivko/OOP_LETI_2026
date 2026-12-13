#ifndef BATTLE_H_
#define BATTLE_H_

#include <optional>
#include <random>
#include <string>

#include "ability_factory.h"
#include "battle_state.h"
#include "event_log.h"
#include "game_ui.h"
#include "enemy_controller.h"
#include "factory.h"
#include "field.h"
#include "fog_of_war.h"
#include "inventory.h"
#include "player_controller.h"
#include "robot.h"
#include "status_factory.h"

class Battle {
public:
	enum class Result { kSave, kLoad, kMenu, kLost, kCleared, kEndTurn };

	Battle(GameUi& ui, BattleState& state, const EventLog& log);
	Result Run(const std::string& message);
	void ChooseAbilityReward(Robot& player, const std::string& title,
	                         bool allow_upgrades = true);

private:
	enum class AbilityResult { kUsed, kNoEnergy, kOverloaded, kNoTarget };

	static constexpr int kExperienceForHit = 1;
	static constexpr int kExperienceForKill = 5;

	void EquipEnemy(Robot& enemy);
	bool IsCleared() const;
	Result PlayerTurn();
	void EnemiesTurn();
	void EndTurn();

	void Dash(Robot& robot, int dx, int dy, int max_cells);
	bool TryMove(Robot& robot, int dx, int dy);
	void AttackFactory(Robot& robot, Factory& factory);

	std::string UsePlayerAbility(int index);
	AbilityResult UseAbility(Robot& robot, int index,
	                         std::optional<AbilityTarget> target);
	bool ApplyAbility(Ability& ability, Robot& robot,
	                  std::optional<AbilityTarget> target);

	std::string OpenInventory();
	std::string CollectItems();

	void GiveExperience(Robot& robot, int amount);
	void RemoveDeadRobots(Robot* killer);

	void Render(const std::string& message);
	std::string DescribeRobot(const Robot& robot) const;

	GameUi& ui_;
	BattleState& state_;
	const EventLog& log_;
	Field& field_;
	EnemyController enemy_controller_;
	AbilityFactory ability_factory_;
	StatusFactory status_factory_;
	std::string message_;
};

#endif
