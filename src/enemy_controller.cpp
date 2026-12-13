#include "enemy_controller.h"

#include <cstdlib>

#include "heal.h"
#include "teleport.h"

int EnemyController::ChooseMove(const Robot& robot, const Field& field, int& dx,
                                int& dy) const {
	const Robot* player = field.GetPlayer();
	if (player == nullptr) {
		return 0;
	}

	int x = robot.GetX();
	int y = robot.GetY();
	int target_x = player->GetX();
	int target_y = player->GetY();
	if (!robot.CanSee(target_x, target_y)) {
		return 0;
	}
	int best_distance = Distance(x, y, target_x, target_y);
	bool found = false;

	const int steps_x[] = {0, 0, -1, 1};
	const int steps_y[] = {-1, 1, 0, 0};
	for (int i = 0; i < 4; ++i) {
		int next_x = x + steps_x[i];
		int next_y = y + steps_y[i];
		bool is_target = next_x == target_x && next_y == target_y;
		if (!is_target && !field.IsFree(next_x, next_y)) {
			continue;
		}
		int distance = Distance(next_x, next_y, target_x, target_y);
		if (distance < best_distance) {
			best_distance = distance;
			dx = steps_x[i];
			dy = steps_y[i];
			found = true;
		}
	}
	if (!found) {
		return 0;
	}
	if (dx != 0) {
		return std::abs(target_x - x);
	}
	return std::abs(target_y - y);
}

bool EnemyController::ChooseAbility(const Robot& robot, const Field& field,
                                    int& index,
                                    std::optional<AbilityTarget>& target) const {
	target.reset();
	const AbilitySet& abilities = robot.GetAbilities();
	for (int i = 0; i < abilities.GetCount(); ++i) {
		const Ability& ability = abilities.Get(i);
		if (robot.GetEnergy().GetCurrent() < ability.GetEnergyCost()) {
			continue;
		}
		if (dynamic_cast<const Heal*>(&ability) != nullptr &&
		    NeedsHealing(robot)) {
			index = i;
			return true;
		}
		if (const auto* teleport = dynamic_cast<const Teleport*>(&ability)) {
			AbilityTarget destination{};
			if (FindTeleportTarget(robot, field, teleport->GetRange(),
			                       destination.x, destination.y)) {
				index = i;
				target = destination;
				return true;
			}
		}
	}
	return false;
}

bool EnemyController::NeedsHealing(const Robot& robot) const {
	return robot.GetHealth().GetCurrent() * 2 < robot.GetHealth().GetMaximum();
}

bool EnemyController::FindTeleportTarget(const Robot& robot, const Field& field,
                                         int range, int& target_x,
                                         int& target_y) const {
	const Robot* player = field.GetPlayer();
	if (player == nullptr || !robot.CanSee(player->GetX(), player->GetY())) {
		return false;
	}
	int best_distance =
	    Distance(robot.GetX(), robot.GetY(), player->GetX(), player->GetY());
	if (best_distance <= kCloseDistance) {
		return false;
	}
	bool found = false;
	for (int y = robot.GetY() - range; y <= robot.GetY() + range; ++y) {
		for (int x = robot.GetX() - range; x <= robot.GetX() + range; ++x) {
			if (!field.IsFree(x, y)) {
				continue;
			}
			int distance = Distance(x, y, player->GetX(), player->GetY());
			if (distance < best_distance) {
				best_distance = distance;
				target_x = x;
				target_y = y;
				found = true;
			}
		}
	}
	return found;
}

int EnemyController::Distance(int x1, int y1, int x2, int y2) const {
	return std::abs(x1 - x2) + std::abs(y1 - y2);
}
