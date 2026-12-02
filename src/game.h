#ifndef GAME_H_
#define GAME_H_

#include <random>
#include <string>

#include "console_view.h"
#include "enemy_controller.h"
#include "factory.h"
#include "field.h"
#include "fog_of_war.h"
#include "player_controller.h"
#include "robot.h"

class Game {
public:
	Game(ConsoleView& view, PlayerController& player_controller,
	     std::mt19937& random);

	void Run();

private:
	static constexpr int kFieldWidth = 20;
	static constexpr int kFieldHeight = 12;
	static constexpr double kWallChance = 0.2;
	static constexpr double kGrassChance = 0.15;
	static constexpr double kSwampChance = 0.07;
	static constexpr int kEnemyCount = 4;
	static constexpr int kExperienceForHit = 1;
	static constexpr int kExperienceForKill = 5;

	void CreateWorld();
	void FindFreeArea(int size, int& x, int& y);

	bool PlayerTurn();
	void EnemiesTurn();
	void EndTurn();

	void Dash(Robot& robot, int dx, int dy, int max_cells);
	bool TryMove(Robot& robot, int dx, int dy);
	void AttackFactory(Robot& robot, Factory& factory);

	void ShowResult(const std::string& message);

	ConsoleView& view_;
	PlayerController& player_controller_;
	std::mt19937& random_;
	Field field_;
	FogOfWar fog_of_war_;
	EnemyController enemy_controller_;
	int turn_ = 1;
};

#endif
