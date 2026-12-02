#include "game.h"

Game::Game(ConsoleView& view, PlayerController& player_controller,
           std::mt19937& random)
    : view_(view),
      player_controller_(player_controller),
      random_(random),
      field_(kFieldWidth, kFieldHeight),
      fog_of_war_(kFieldWidth, kFieldHeight) {
	CreateWorld();
}

void Game::Run() {
	while (true) {
		fog_of_war_.Update(field_);
		view_.Draw(field_, fog_of_war_, turn_);
		if (field_.GetPlayer() == nullptr) {
			ShowResult("Defeat! Press any key.");
			return;
		}
		if (field_.GetEnemies().empty() && field_.GetFactories().empty()) {
			ShowResult("Victory! Press any key.");
			return;
		}

		if (!PlayerTurn()) {
			return;
		}
		EnemiesTurn();
		EndTurn();
	}
}

void Game::CreateWorld() {
	Robot player(Robot::Team::kPlayer, 100, 50, 15, 4, 3);
	Robot enemy(Robot::Team::kEnemy, 40, 20, 7, 3, 2);
	int x = 0;
	int y = 0;

	FindFreeArea(Factory::kSize, x, y);
	field_.AddFactory(Factory(10, 60, enemy), x, y);
	field_.GenerateWalls(random_, kWallChance);
	field_.GenerateTerrain(random_, kGrassChance, kSwampChance);

	FindFreeArea(1, x, y);
	field_.AddRobot(player, x, y);
	for (int i = 0; i < kEnemyCount; ++i) {
		FindFreeArea(1, x, y);
		field_.AddRobot(enemy, x, y);
	}
}

void Game::FindFreeArea(int size, int& x, int& y) {
	std::uniform_int_distribution<int> random_x(0, kFieldWidth - size);
	std::uniform_int_distribution<int> random_y(0, kFieldHeight - size);
	do {
		x = random_x(random_);
		y = random_y(random_);
	} while (!field_.IsFreeArea(x, y, size));
}

bool Game::PlayerTurn() {
	Robot& player = *field_.GetPlayer();
	int dx = 0;
	int dy = 0;
	int max_cells = player.GetSpeed();
	switch (player_controller_.ReadCommand()) {
		case PlayerController::Command::kQuit:
			return false;
		case PlayerController::Command::kSkip:
			return true;
		case PlayerController::Command::kUp:
			dy = -1;
			break;
		case PlayerController::Command::kDown:
			dy = 1;
			break;
		case PlayerController::Command::kLeft:
			dx = -1;
			break;
		case PlayerController::Command::kRight:
			dx = 1;
			break;
		case PlayerController::Command::kStepUp:
			dy = -1;
			max_cells = 1;
			break;
		case PlayerController::Command::kStepDown:
			dy = 1;
			max_cells = 1;
			break;
		case PlayerController::Command::kStepLeft:
			dx = -1;
			max_cells = 1;
			break;
		case PlayerController::Command::kStepRight:
			dx = 1;
			max_cells = 1;
			break;
	}
	Dash(player, dx, dy, max_cells);
	return true;
}

void Game::EnemiesTurn() {
	for (Robot* enemy : field_.GetEnemies()) {
		if (field_.GetPlayer() == nullptr) {
			return;
		}
		int dx = 0;
		int dy = 0;
		int cells = enemy_controller_.ChooseMove(*enemy, field_, dx, dy);
		if (cells > 0) {
			Dash(*enemy, dx, dy, cells);
		}
	}
}

void Game::EndTurn() {
	if (field_.GetPlayer() != nullptr) {
		field_.GetPlayer()->RestoreEnergy();
	}
	for (Robot* enemy : field_.GetEnemies()) {
		enemy->RestoreEnergy();
	}
	for (Factory* factory : field_.GetFactories()) {
		if (factory->Tick()) {
			field_.AddRobotNear(*factory, factory->Produce());
		}
	}
	++turn_;
}

void Game::Dash(Robot& robot, int dx, int dy, int max_cells) {
	int moves = robot.GetSpeed();
	for (int cells = 0; cells < max_cells; ++cells) {
		int cost = field_.GetStepCost(field_.GetX(robot), field_.GetY(robot));
		if (moves < cost || !TryMove(robot, dx, dy)) {
			return;
		}
		moves -= cost;
	}
}

bool Game::TryMove(Robot& robot, int dx, int dy) {
	int x = field_.GetX(robot) + dx;
	int y = field_.GetY(robot) + dy;
	if (!field_.IsPassable(x, y)) {
		return false;
	}

	Factory* factory = field_.GetFactoryAt(x, y);
	if (factory != nullptr) {
		AttackFactory(robot, *factory);
		return false;
	}

	Robot* other = field_.GetRobotAt(x, y);
	if (other == nullptr) {
		field_.MoveRobot(robot, x, y);
		return true;
	}

	robot.InteractWith(*other);
	if (other->GetTeam() != robot.GetTeam()) {
		robot.AddExperience(kExperienceForHit);
		if (!other->IsAlive()) {
			robot.AddExperience(kExperienceForKill);
			field_.RemoveRobot(*other);
		}
	}
	return false;
}

void Game::AttackFactory(Robot& robot, Factory& factory) {
	if (robot.IsEnemy()) {
		return;
	}
	factory.TakeDamage(robot.GetAttack());
	robot.AddExperience(kExperienceForHit);
	if (factory.IsDestroyed()) {
		robot.AddExperience(kExperienceForKill);
		field_.RemoveFactory(factory);
	}
}

void Game::ShowResult(const std::string& message) {
	view_.ShowMessage(message);
	view_.ReadKey();
}
