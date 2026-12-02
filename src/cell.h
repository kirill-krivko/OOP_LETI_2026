#ifndef CELL_H_
#define CELL_H_

#include <memory>
#include <stdexcept>
#include <vector>

#include "status.h"

class Factory;
class Robot;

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

	int GetStatusCount() const { return static_cast<int>(statuses_.size()); }
	const Status& GetStatus(int index) const { return *statuses_.at(index); }
	void AddStatus(const Status& status) {
		statuses_.push_back(status.Clone());
	}
	void RemoveStatus(int index) {
		if (index < 0 || index >= GetStatusCount()) {
			throw std::out_of_range("status index is out of range");
		}
		statuses_.erase(statuses_.begin() + index);
	}

private:
	bool passable_ = true;
	int difficulty_ = 0;
	Robot* robot_ = nullptr;
	Factory* factory_ = nullptr;
	std::vector<std::shared_ptr<Status>> statuses_;
};

#endif
