#ifndef GAME_H_
#define GAME_H_

#include <random>
#include <string>

#include "ability_factory.h"
#include "console_view.h"
#include "enemy_controller.h"
#include "factory.h"
#include "field.h"
#include "fog_of_war.h"
#include "inventory.h"
#include "player_controller.h"
#include "robot.h"
#include "status_factory.h"

class Game {
public:
	Game(ConsoleView& view, PlayerController& player_controller,
	     std::mt19937& random);

	void Run();

private:
	enum class AbilityResult { kUsed, kNoEnergy, kOverloaded, kNoTarget };

	static constexpr int kFieldWidth = 20;
	static constexpr int kFieldHeight = 12;
	static constexpr double kWallChance = 0.2;
	static constexpr double kGrassChance = 0.15;
	static constexpr double kSwampChance = 0.07;
	static constexpr double kOneStatusChance = 0.08;
	static constexpr double kTwoStatusesChance = 0.02;
	static constexpr int kEnemyCount = 4;
	static constexpr int kExperienceForHit = 1;
	static constexpr int kExperienceForKill = 5;

	void CreateWorld();
	void FindFreeArea(int size, int& x, int& y);
	void EquipEnemy(Robot& enemy);

	bool PlayerTurn();
	void EnemiesTurn();
	void EndTurn();

	void Dash(Robot& robot, int dx, int dy, int max_cells);
	bool TryMove(Robot& robot, int dx, int dy);
	void AttackFactory(Robot& robot, Factory& factory);

	std::string UsePlayerAbility(int index);
	AbilityResult UseAbility(Robot& robot, int index, int target_x,
	                         int target_y);
	bool ChooseTarget(const Robot& player, int range, int& x, int& y);
	void ChooseAbilityReward(Robot& player, const std::string& title);

	std::string OpenInventory();
	std::string CollectItems();

	void GiveExperience(Robot& robot, int amount);
	void RemoveDeadRobots(Robot* killer);

	void Render(const std::string& message);
	void ShowResult(const std::string& message);

	ConsoleView& view_;
	PlayerController& player_controller_;
	std::mt19937& random_;
	Field field_;
	FogOfWar fog_of_war_;
	EnemyController enemy_controller_;
	AbilityFactory ability_factory_;
	StatusFactory status_factory_;
	Inventory inventory_;
	std::string message_;
	int turn_ = 1;
};

#endif
