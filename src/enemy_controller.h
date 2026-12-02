#ifndef ENEMY_CONTROLLER_H_
#define ENEMY_CONTROLLER_H_

#include "field.h"
#include "robot.h"

class EnemyController {
public:
	int ChooseMove(const Robot& robot, const Field& field, int& dx,
	               int& dy) const;

private:
	int Distance(int x1, int y1, int x2, int y2) const;
};

#endif
