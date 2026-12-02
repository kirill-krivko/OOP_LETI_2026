#ifndef CELL_H_
#define CELL_H_

#include "factory.h"
#include "robot.h"

class Cell {
public:
	bool IsPassable() const { return passable_; }
	void SetPassable(bool passable) { passable_ = passable; }

	Robot* GetRobot() const { return robot_; }
	void SetRobot(Robot* robot) { robot_ = robot; }

	int GetDifficulty() const { return difficulty_; }
	void SetDifficulty(int difficulty) { difficulty_ = difficulty; }

	Factory* GetFactory() const { return factory_; }
	void SetFactory(Factory* factory) { factory_ = factory; }

private:
	bool passable_ = true;
	int difficulty_ = 0;
	Robot* robot_ = nullptr;
	Factory* factory_ = nullptr;
};

#endif
