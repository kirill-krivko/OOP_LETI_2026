#include "enemy_controller.h"

#include <cstdlib>

int EnemyController::ChooseMove(const Robot& robot, const Field& field, int& dx,
                                int& dy) const {
	const Robot* player = field.GetPlayer();
	if (player == nullptr) {
		return 0;
	}

	int x = field.GetX(robot);
	int y = field.GetY(robot);
	int target_x = field.GetX(*player);
	int target_y = field.GetY(*player);
	if (!robot.CanSee(target_x - x, target_y - y)) {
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

int EnemyController::Distance(int x1, int y1, int x2, int y2) const {
	return std::abs(x1 - x2) + std::abs(y1 - y2);
}
