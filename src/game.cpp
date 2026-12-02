#include "game.h"

#include <vector>

Game::Game(ConsoleView& view, PlayerController& player_controller,
           std::mt19937& random)
    : view_(view),
      player_controller_(player_controller),
      random_(random),
      field_(kFieldWidth, kFieldHeight, random),
      fog_of_war_(kFieldWidth, kFieldHeight) {
	CreateWorld();
}

void Game::Run() {
	ChooseAbilityReward(*field_.GetPlayer(), "Choose your starting ability:");
	while (true) {
		Render(message_);
		message_.clear();
		if (field_.GetPlayer() == nullptr) {
			ShowResult("Defeat! Press any key.");
			return;
		}
		if (field_.GetEnemyCount() == 0 && field_.GetFactoryCount() == 0) {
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
	field_.GenerateWalls(kWallChance);
	field_.GenerateTerrain(kGrassChance, kSwampChance);
	field_.GenerateStatuses(status_factory_, kOneStatusChance,
	                        kTwoStatusesChance);

	FindFreeArea(1, x, y);
	field_.AddRobot(player, x, y);
	for (int i = 0; i < kEnemyCount; ++i) {
		Robot equipped = enemy;
		EquipEnemy(equipped);
		FindFreeArea(1, x, y);
		field_.AddRobot(equipped, x, y);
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

void Game::EquipEnemy(Robot& enemy) {
	enemy.AddAbility(*ability_factory_.CreateForEnemy(random_));
}

bool Game::PlayerTurn() {
	Robot& player = *field_.GetPlayer();
	while (true) {
		int dx = 0;
		int dy = 0;
		int max_cells = player.GetSpeed();
		switch (player_controller_.ReadCommand()) {
			case PlayerController::Command::kQuit:
				return false;
			case PlayerController::Command::kSkip:
				return true;
			case PlayerController::Command::kSwitchView:
				view_.NextMode();
				Render("");
				continue;
			case PlayerController::Command::kAbility1:
				Render(UsePlayerAbility(0));
				continue;
			case PlayerController::Command::kAbility2:
				Render(UsePlayerAbility(1));
				continue;
			case PlayerController::Command::kAbility3:
				Render(UsePlayerAbility(2));
				continue;
			case PlayerController::Command::kAbility4:
				Render(UsePlayerAbility(3));
				continue;
			case PlayerController::Command::kInventory:
				Render(OpenInventory());
				continue;
			case PlayerController::Command::kConfirm:
			case PlayerController::Command::kCancel:
				continue;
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
		message_ = CollectItems();
		return true;
	}
}

void Game::EnemiesTurn() {
	for (Robot* enemy : field_.GetEnemies()) {
		if (field_.GetPlayer() == nullptr) {
			return;
		}
		int index = 0;
		int target_x = 0;
		int target_y = 0;
		while (enemy_controller_.ChooseAbility(*enemy, field_, index, target_x,
		                                       target_y)) {
			if (UseAbility(*enemy, index, target_x, target_y) !=
			    AbilityResult::kUsed) {
				break;
			}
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
		field_.GetPlayer()->EndTurn();
	}
	for (Robot* enemy : field_.GetEnemies()) {
		enemy->EndTurn();
	}
	RemoveDeadRobots(nullptr);
	for (Factory* factory : field_.GetFactories()) {
		if (factory->Tick()) {
			Robot enemy = factory->Produce();
			EquipEnemy(enemy);
			field_.AddRobotNear(*factory, enemy);
		}
	}
	++turn_;
}

void Game::Dash(Robot& robot, int dx, int dy, int max_cells) {
	int moves = robot.GetSpeed();
	for (int cells = 0; cells < max_cells; ++cells) {
		if (!robot.CanMove()) {
			return;
		}
		int cost = field_.GetStepCost(robot.GetX(), robot.GetY());
		if (moves < cost || !TryMove(robot, dx, dy)) {
			return;
		}
		moves -= cost;
	}
}

bool Game::TryMove(Robot& robot, int dx, int dy) {
	int x = robot.GetX() + dx;
	int y = robot.GetY() + dy;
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
		GiveExperience(robot, kExperienceForHit);
		RemoveDeadRobots(&robot);
	}
	return false;
}

void Game::AttackFactory(Robot& robot, Factory& factory) {
	if (robot.IsEnemy()) {
		return;
	}
	factory.TakeDamage(robot.GetAttack());
	GiveExperience(robot, kExperienceForHit);
	if (factory.IsDestroyed()) {
		field_.RemoveFactory(factory);
		GiveExperience(robot, kExperienceForKill);
	}
}

std::string Game::UsePlayerAbility(int index) {
	Robot& player = *field_.GetPlayer();
	if (index >= player.GetAbilities().GetCount()) {
		return "No ability in this slot";
	}
	const Ability& ability = player.GetAbilities().Get(index);
	int x = player.GetX();
	int y = player.GetY();
	if (ability.NeedsTarget() &&
	    !ChooseTarget(player, ability.GetRange(), x, y)) {
		return "Cancelled";
	}

	std::string name = ability.GetName();
	switch (UseAbility(player, index, x, y)) {
		case AbilityResult::kUsed:
			return name + " used. " + CollectItems();
		case AbilityResult::kNoEnergy:
			return "Not enough energy";
		case AbilityResult::kOverloaded:
			return "Overloaded! The ability did not work";
		case AbilityResult::kNoTarget:
			return "Invalid target";
	}
	return "";
}

Game::AbilityResult Game::UseAbility(Robot& robot, int index, int target_x,
                                     int target_y) {
	Ability& ability = robot.GetAbilities().Get(index);
	if (robot.TryBlockAbility()) {
		return AbilityResult::kOverloaded;
	}
	int cost = ability.GetEnergyCost();
	if (robot.GetEnergy().GetCurrent() < cost) {
		return AbilityResult::kNoEnergy;
	}
	if (!ability.Use(robot, field_, target_x, target_y)) {
		return AbilityResult::kNoTarget;
	}
	robot.SpendEnergy(cost);
	RemoveDeadRobots(&robot);
	return AbilityResult::kUsed;
}

bool Game::ChooseTarget(const Robot& player, int range, int& x, int& y) {
	while (true) {
		Render("Target: wasd - move, Enter - use, Esc - cancel");
		view_.DrawCursor(x, y);
		int next_x = x;
		int next_y = y;
		switch (player_controller_.ReadCommand()) {
			case PlayerController::Command::kConfirm:
				return true;
			case PlayerController::Command::kCancel:
			case PlayerController::Command::kQuit:
				return false;
			case PlayerController::Command::kUp:
			case PlayerController::Command::kStepUp:
				--next_y;
				break;
			case PlayerController::Command::kDown:
			case PlayerController::Command::kStepDown:
				++next_y;
				break;
			case PlayerController::Command::kLeft:
			case PlayerController::Command::kStepLeft:
				--next_x;
				break;
			case PlayerController::Command::kRight:
			case PlayerController::Command::kStepRight:
				++next_x;
				break;
			default:
				break;
		}
		if (field_.Contains(next_x, next_y) &&
		    player.IsInRange(next_x, next_y, range)) {
			x = next_x;
			y = next_y;
		}
	}
}

void Game::ChooseAbilityReward(Robot& player, const std::string& title) {
	std::vector<std::string> options;
	for (int i = 0; i < ability_factory_.GetCount(); ++i) {
		auto ability = ability_factory_.Create(i);
		const Ability* owned = player.GetAbilities().Find(ability->GetName());
		if (owned != nullptr) {
			options.push_back("Upgrade " + owned->GetName() + " (now " +
			                  owned->GetDescription() + ")");
		} else {
			options.push_back("New: " + ability->GetName() + " - " +
			                  ability->GetDescription() + ", energy " +
			                  std::to_string(ability->GetEnergyCost()));
		}
	}
	view_.ShowMenu(title, options);

	auto chosen = ability_factory_.Create(
	    player_controller_.ReadChoice(ability_factory_.GetCount()));
	Ability* owned = player.GetAbilities().Find(chosen->GetName());
	if (owned != nullptr) {
		owned->Upgrade();
	} else {
		player.AddAbility(*chosen);
	}
}

std::string Game::OpenInventory() {
	if (inventory_.GetCount() == 0) {
		return "Inventory is empty";
	}
	std::vector<std::string> options;
	for (int i = 0; i < inventory_.GetCount(); ++i) {
		const Item& item = inventory_.Get(i);
		options.push_back(item.GetName() + " - " + item.GetDescription());
	}
	view_.ShowMenu("Inventory (Esc - close):", options);
	int choice = player_controller_.ReadChoice(inventory_.GetCount(), true);
	if (choice < 0) {
		return "";
	}
	std::string name = inventory_.Get(choice).GetName();
	inventory_.Use(choice, *field_.GetPlayer());
	return name + " used";
}

std::string Game::CollectItems() {
	std::string message;
	Robot* player = field_.GetPlayer();
	if (player == nullptr) {
		return message;
	}
	for (auto item = player->TakeItem(); item != nullptr;
	     item = player->TakeItem()) {
		if (inventory_.Add(*item)) {
			message += "Picked up: " + item->GetName() + ". ";
		} else {
			message += "Inventory is full. ";
		}
	}
	return message;
}

void Game::GiveExperience(Robot& robot, int amount) {
	int old_rank = robot.GetRank();
	robot.AddExperience(amount);
	if (robot.IsEnemy()) {
		return;
	}
	for (int rank = old_rank; rank < robot.GetRank(); ++rank) {
		ChooseAbilityReward(robot, "Rank up! Choose a new ability or upgrade:");
	}
}

void Game::RemoveDeadRobots(Robot* killer) {
	std::vector<Robot*> dead;
	for (Robot* enemy : field_.GetEnemies()) {
		if (!enemy->IsAlive()) {
			dead.push_back(enemy);
		}
	}
	Robot* player = field_.GetPlayer();
	if (player != nullptr && !player->IsAlive()) {
		dead.push_back(player);
	}
	for (Robot* robot : dead) {
		field_.RemoveRobot(*robot);
		if (killer != nullptr) {
			GiveExperience(*killer, kExperienceForKill);
		}
	}
}

void Game::Render(const std::string& message) {
	fog_of_war_.Update(field_);
	view_.Draw(field_, fog_of_war_, inventory_, turn_);
	view_.ShowMessage(message);
}

void Game::ShowResult(const std::string& message) {
	view_.ShowMessage(message);
	view_.ReadKey();
}
