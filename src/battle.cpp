#include "battle.h"

#include <vector>

#include "field_ability.h"
#include "self_ability.h"
#include "targeted_ability.h"

Battle::Battle(GameUi& ui, BattleState& state, const EventLog& log)
    : ui_(ui), state_(state), log_(log), field_(*state.field) {}

bool Battle::IsCleared() const {
	return field_.GetEnemyCount() == 0 && field_.GetFactoryCount() == 0;
}

Battle::Result Battle::Run(const std::string& message) {
	message_ = message;
	while (true) {
		Render(message_);
		message_.clear();
		if (field_.GetPlayer() == nullptr) return Result::kLost;
		if (IsCleared()) return Result::kCleared;

		Result result = PlayerTurn();
		if (result != Result::kEndTurn) return result;
		if (field_.GetPlayer() == nullptr) return Result::kLost;
		if (IsCleared()) return Result::kCleared;
		EnemiesTurn();
		EndTurn();
	}
}

void Battle::EquipEnemy(Robot& enemy) {
	enemy.AddAbility(*ability_factory_.CreateForEnemy(state_.random));
}

Battle::Result Battle::PlayerTurn() {
	Robot& player = *field_.GetPlayer();
	while (true) {
		int dx = 0;
		int dy = 0;
		int max_cells = player.GetSpeed();
		using Command = PlayerController::Command;
		const Command command = ui_.NextCommand();
		switch (command) {
			case Command::kQuit:
				return Result::kMenu;
			case Command::kSave:
				return Result::kSave;
			case Command::kLoad:
				return Result::kLoad;
			case Command::kSkip:
				log_.Write(EventLog::kGameInfo, "Player skipped the turn");
				return Result::kEndTurn;
			case Command::kSwitchView:
				ui_.NextView();
				Render("");
				continue;
			case Command::kAbility1:
			case Command::kAbility2:
			case Command::kAbility3:
			case Command::kAbility4: {
				int slot = static_cast<int>(command) - static_cast<int>(Command::kAbility1);
				Render(UsePlayerAbility(slot));
				if (field_.GetPlayer() == nullptr) return Result::kLost;
				if (IsCleared()) return Result::kCleared;
				continue;
			}
			case Command::kInventory:
				Render(OpenInventory());
				continue;
			case Command::kConfirm:
			case Command::kCancel:
				continue;
			case Command::kUp:
				dy = -1;
				break;
			case Command::kDown:
				dy = 1;
				break;
			case Command::kLeft:
				dx = -1;
				break;
			case Command::kRight:
				dx = 1;
				break;
			case Command::kStepUp:
				dy = -1;
				max_cells = 1;
				break;
			case Command::kStepDown:
				dy = 1;
				max_cells = 1;
				break;
			case Command::kStepLeft:
				dx = -1;
				max_cells = 1;
				break;
			case Command::kStepRight:
				dx = 1;
				max_cells = 1;
				break;
		}
		Dash(player, dx, dy, max_cells);
		message_ = CollectItems();
		return Result::kEndTurn;
	}
}

void Battle::EnemiesTurn() {
	for (Robot* enemy : field_.GetEnemies()) {
		if (field_.GetPlayer() == nullptr) {
			return;
		}
		log_.Write(EventLog::kGameInfo, DescribeRobot(*enemy) + " starts its turn");
		int index = 0;
		std::optional<AbilityTarget> target;
		while (enemy_controller_.ChooseAbility(*enemy, field_, index, target)) {
			if (UseAbility(*enemy, index, target) != AbilityResult::kUsed) {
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

void Battle::EndTurn() {
	Robot* player = field_.GetPlayer();
	if (player != nullptr) {
		if (state_.modifiers & BattleState::kRandomStatus) {
			auto status = status_factory_.CreateEffect(state_.random);
			player->AddStatus(*status);
			log_.Write(EventLog::kGameInfo, "Player got " + status->GetName());
		}
		player->EndTurn();
	}
	for (Robot* enemy : field_.GetEnemies()) {
		enemy->EndTurn();
	}
	RemoveDeadRobots(nullptr);
	for (Factory* factory : field_.GetFactories()) {
		if (factory->Tick()) {
			Robot enemy = factory->Produce();
			EquipEnemy(enemy);
			if (field_.AddRobotNear(*factory, enemy)) {
				log_.Write(EventLog::kGameInfo, "Factory at " +
				    std::to_string(factory->GetX()) + "," +
				    std::to_string(factory->GetY()) + " produced an enemy");
			}
		}
	}
	++state_.turn;
	state_.ability_used = false;
}

void Battle::Dash(Robot& robot, int dx, int dy, int max_cells) {
	int moves = robot.GetSpeed();
	for (int cells = 0; cells < max_cells; ++cells) {
		if (!robot.CanMove()) {
			log_.Write(EventLog::kGameError, DescribeRobot(robot) + " cannot move while slowed");
			return;
		}
		int cost = field_.GetStepCost(robot.GetX(), robot.GetY());
		if (moves < cost || !TryMove(robot, dx, dy)) {
			return;
		}
		moves -= cost;
	}
}

bool Battle::TryMove(Robot& robot, int dx, int dy) {
	int x = robot.GetX() + dx;
	int y = robot.GetY() + dy;
	if (!field_.IsPassable(x, y)) {
		log_.Write(EventLog::kGameError, DescribeRobot(robot) +
		    (field_.Contains(x, y) ? " tried to enter a wall" : " tried to leave the field"));
		return false;
	}

	Factory* factory = field_.GetFactoryAt(x, y);
	if (factory != nullptr) {
		AttackFactory(robot, *factory);
		return false;
	}

	Robot* other = field_.GetRobotAt(x, y);
	if (other == nullptr) {
		std::string actor = DescribeRobot(robot);
		field_.MoveRobot(robot, x, y);
		log_.Write(EventLog::kGameInfo, actor + " moved to " + std::to_string(x)
		    + "," + std::to_string(y));
		return true;
	}

	log_.Write(EventLog::kGameInfo, DescribeRobot(robot) + " interacted with " + DescribeRobot(*other));
	robot.InteractWith(*other);
	if (other->GetTeam() != robot.GetTeam()) {
		GiveExperience(robot, kExperienceForHit);
		RemoveDeadRobots(&robot);
	}
	return false;
}

void Battle::AttackFactory(Robot& robot, Factory& factory) {
	if (robot.IsEnemy()) {
		return;
	}
	log_.Write(EventLog::kGameInfo, DescribeRobot(robot) + " attacked a factory");
	factory.TakeDamage(robot.GetAttack());
	GiveExperience(robot, kExperienceForHit);
	if (factory.IsDestroyed()) {
		field_.RemoveFactory(factory);
		GiveExperience(robot, kExperienceForKill);
	}
}

std::string Battle::UsePlayerAbility(int index) {
	Robot& player = *field_.GetPlayer();
	if ((state_.modifiers & BattleState::kOneAbility) && state_.ability_used) {
		log_.Write(EventLog::kGameError, "Player reached the ability limit");
		return "Only one ability per turn";
	}
	if (index >= player.GetAbilities().GetCount()) {
		return "No ability in this slot";
	}
	const Ability& ability = player.GetAbilities().Get(index);
	std::optional<AbilityTarget> target;
	if (const auto* targeted = dynamic_cast<const TargetedAbility*>(&ability)) {
		target = ui_.ChooseTarget(state_, player, targeted->GetRange());
		if (!target) return "Cancelled";
	}

	std::string name = ability.GetName();
	switch (UseAbility(player, index, target)) {
		case AbilityResult::kUsed:
			state_.ability_used = true;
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

Battle::AbilityResult Battle::UseAbility(
    Robot& robot, int index, std::optional<AbilityTarget> target) {
	Ability& ability = robot.GetAbilities().Get(index);
	std::string action = DescribeRobot(robot) + " tried " + ability.GetName();
	if (target) {
		action += " at " + std::to_string(target->x) + "," + std::to_string(target->y);
	}
	if (robot.TryBlockAbility()) {
		log_.Write(EventLog::kGameError, action + ": overloaded");
		return AbilityResult::kOverloaded;
	}
	int cost = ability.GetEnergyCost();
	if (robot.GetEnergy().GetCurrent() < cost) {
		log_.Write(EventLog::kGameError, action + ": not enough energy");
		return AbilityResult::kNoEnergy;
	}
	if (!ApplyAbility(ability, robot, target)) {
		log_.Write(EventLog::kGameError, action + ": invalid target");
		return AbilityResult::kNoTarget;
	}
	robot.SpendEnergy(cost);
	log_.Write(EventLog::kGameInfo, action + ": success");
	RemoveDeadRobots(&robot);
	return AbilityResult::kUsed;
}

bool Battle::ApplyAbility(Ability& ability, Robot& robot,
                        std::optional<AbilityTarget> target) {
	if (auto* self = dynamic_cast<SelfAbility*>(&ability)) {
		return self->Use(robot);
	}
	if (auto* field = dynamic_cast<FieldAbility*>(&ability)) {
		return field->Use(robot, field_);
	}
	if (auto* targeted = dynamic_cast<TargetedAbility*>(&ability)) {
		return target.has_value() && targeted->Use(robot, field_, *target);
	}
	return false;
}

void Battle::ChooseAbilityReward(Robot& player, const std::string& title,
                                 bool allow_upgrades) {
	std::vector<std::string> options;
	std::vector<int> choices;
	for (int i = 0; i < ability_factory_.GetCount(); ++i) {
		auto ability = ability_factory_.Create(i);
		const Ability* owned = player.GetAbilities().Find(ability->GetName());
		if (owned != nullptr && !allow_upgrades) continue;
		choices.push_back(i);
		options.push_back((owned ? "Upgrade " : "New: ") + ability->GetName()
		    + " - " + (owned ? owned : ability.get())->GetDescription());
	}
	if (choices.empty()) return;
	int choice = ui_.Choose(title, options);
	if (choice < 0) return;
	auto chosen = ability_factory_.Create(choices[choice]);
	Ability* owned = player.GetAbilities().Find(chosen->GetName());
	if (owned) {
		owned->Upgrade();
	} else {
		player.AddAbility(*chosen);
	}
}

std::string Battle::OpenInventory() {
	if (state_.inventory.GetCount() == 0) {
		return "Inventory is empty";
	}
	std::vector<std::string> options;
	for (int i = 0; i < state_.inventory.GetCount(); ++i) {
		const Item& item = state_.inventory.Get(i);
		options.push_back(item.GetName() + " - " + item.GetDescription());
	}
	int choice = ui_.Choose("Inventory (cancel to close):", options, true);
	if (choice < 0) {
		return "";
	}
	std::string name = state_.inventory.Get(choice).GetName();
	state_.inventory.Use(choice, *field_.GetPlayer());
	log_.Write(EventLog::kGameInfo, "Player used item " + name);
	return name + " used";
}

std::string Battle::CollectItems() {
	std::string message;
	Robot* player = field_.GetPlayer();
	if (player == nullptr) {
		return message;
	}
	for (auto item = player->TakeItem(); item != nullptr;
	     item = player->TakeItem()) {
		if (state_.inventory.Add(*item)) {
			message += "Picked up: " + item->GetName() + ". ";
		} else {
			message += "Inventory is full. ";
		}
	}
	return message;
}

void Battle::GiveExperience(Robot& robot, int amount) {
	int old_rank = robot.GetRank();
	robot.AddExperience(amount);
	if (robot.IsEnemy()) {
		return;
	}
	for (int rank = old_rank; rank < robot.GetRank(); ++rank) {
		log_.Write(EventLog::kGameInfo, "Player reached rank " + std::to_string(rank + 1));
		ChooseAbilityReward(robot, "Rank up! Choose an ability:",
		                     (state_.modifiers & BattleState::kNoUpgrades) == 0);
	}
}

void Battle::RemoveDeadRobots(Robot* killer) {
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
	// A robot removed from Field cannot be used to award experience.
	int kills = 0;
	if (killer != nullptr && killer->IsAlive()) {
		for (const Robot* robot : dead) {
			if (robot->GetTeam() != killer->GetTeam()) ++kills;
		}
	} else {
		killer = nullptr;
	}
	for (Robot* robot : dead) {
		field_.RemoveRobot(*robot);
	}
	for (int i = 0; i < kills; ++i) {
		GiveExperience(*killer, kExperienceForKill);
	}
}

void Battle::Render(const std::string& message) {
	state_.fog->Update(field_);
	ui_.Draw(state_, message);
}

std::string Battle::DescribeRobot(const Robot& robot) const {
	if (!robot.IsEnemy()) return "Player";
	return "Enemy at " + std::to_string(robot.GetX()) + "," +
	    std::to_string(robot.GetY());
}
