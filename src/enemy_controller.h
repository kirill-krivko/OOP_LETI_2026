#ifndef ENEMY_CONTROLLER_H_
#define ENEMY_CONTROLLER_H_

#include <optional>

#include "ability_target.h"
#include "field.h"
#include "robot.h"

class EnemyController {
public:
	int ChooseMove(const Robot& robot, const Field& field, int& dx,
	               int& dy) const;
	bool ChooseAbility(const Robot& robot, const Field& field, int& index,
	                   std::optional<AbilityTarget>& target) const;

private:
	static constexpr int kCloseDistance = 2;

	bool NeedsHealing(const Robot& robot) const;
	bool FindTeleportTarget(const Robot& robot, const Field& field, int range,
	                        int& target_x, int& target_y) const;
	int Distance(int x1, int y1, int x2, int y2) const;
};

#endif
