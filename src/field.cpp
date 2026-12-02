#include "field.h"

#include <algorithm>
#include <stdexcept>

Field::Field(int width, int height) : width_(width), height_(height) {
	if (width < kMinSize || width > kMaxSize || height < kMinSize ||
	    height > kMaxSize) {
		throw std::invalid_argument("field size is out of range");
	}
	cells_.resize(width * height);
}

int Field::GetWidth() const { return width_; }

int Field::GetHeight() const { return height_; }

bool Field::Contains(int x, int y) const {
	return x >= 0 && x < width_ && y >= 0 && y < height_;
}

bool Field::IsPassable(int x, int y) const {
	return Contains(x, y) && cells_[ToIndex(x, y)].IsPassable();
}

bool Field::IsFree(int x, int y) const {
	if (!IsPassable(x, y)) {
		return false;
	}
	const Cell& cell = cells_[ToIndex(x, y)];
	return cell.GetRobot() == nullptr && cell.GetFactory() == nullptr;
}

bool Field::IsFreeArea(int x, int y, int size) const {
	for (int dy = 0; dy < size; ++dy) {
		for (int dx = 0; dx < size; ++dx) {
			if (!IsFree(x + dx, y + dy)) {
				return false;
			}
		}
	}
	return true;
}

void Field::GenerateWalls(std::mt19937& random, double wall_chance) {
	std::bernoulli_distribution is_wall(wall_chance);
	for (int y = 0; y < height_; ++y) {
		for (int x = 0; x < width_; ++x) {
			if (is_wall(random) && IsFree(x, y) && !HasObstacleAround(x, y)) {
				cells_[ToIndex(x, y)].SetPassable(false);
			}
		}
	}
}

void Field::GenerateTerrain(std::mt19937& random, double grass_chance,
                            double swamp_chance) {
	std::uniform_real_distribution<double> roll(0.0, 1.0);
	for (Cell& cell : cells_) {
		double value = roll(random);
		if (value < swamp_chance) {
			cell.SetDifficulty(kSwamp);
		} else if (value < swamp_chance + grass_chance) {
			cell.SetDifficulty(kGrass);
		}
	}
}

int Field::GetDifficulty(int x, int y) const {
	if (!Contains(x, y)) {
		throw std::invalid_argument("cell is out of the field");
	}
	return cells_[ToIndex(x, y)].GetDifficulty();
}

int Field::GetStepCost(int x, int y) const { return 1 + GetDifficulty(x, y); }

void Field::AddRobot(const Robot& robot, int x, int y) {
	if (!IsFree(x, y)) {
		throw std::invalid_argument("cell is not free");
	}
	bool is_player = robot.GetTeam() == Robot::Team::kPlayer;
	if (is_player && player_ != nullptr) {
		throw std::logic_error("player already exists");
	}
	robots_.push_back(robot);
	Robot* added = &robots_.back();
	cells_[ToIndex(x, y)].SetRobot(added);
	if (is_player) {
		player_ = added;
	}
}

void Field::RemoveRobot(Robot& robot) {
	cells_[FindIndex(robot)].SetRobot(nullptr);
	if (player_ == &robot) {
		player_ = nullptr;
	}
	for (auto it = robots_.begin(); it != robots_.end(); ++it) {
		if (&*it == &robot) {
			robots_.erase(it);
			return;
		}
	}
}

void Field::MoveRobot(Robot& robot, int x, int y) {
	if (!IsFree(x, y)) {
		throw std::invalid_argument("cell is not free");
	}
	cells_[FindIndex(robot)].SetRobot(nullptr);
	cells_[ToIndex(x, y)].SetRobot(&robot);
}

int Field::GetX(const Robot& robot) const { return FindIndex(robot) % width_; }

int Field::GetY(const Robot& robot) const { return FindIndex(robot) / width_; }

Robot* Field::GetRobotAt(int x, int y) const {
	if (!Contains(x, y)) {
		return nullptr;
	}
	return cells_[ToIndex(x, y)].GetRobot();
}

Robot* Field::GetPlayer() const { return player_; }

std::vector<Robot*> Field::GetEnemies() const {
	std::vector<Robot*> enemies;
	for (const Cell& cell : cells_) {
		Robot* robot = cell.GetRobot();
		if (robot != nullptr && robot->IsEnemy()) {
			enemies.push_back(robot);
		}
	}
	return enemies;
}

void Field::AddFactory(const Factory& factory, int x, int y) {
	if (!IsFreeArea(x, y, Factory::kSize)) {
		throw std::invalid_argument("factory area is not free");
	}
	factories_.push_back(factory);
	Factory* added = &factories_.back();
	for (int dy = 0; dy < Factory::kSize; ++dy) {
		for (int dx = 0; dx < Factory::kSize; ++dx) {
			cells_[ToIndex(x + dx, y + dy)].SetFactory(added);
		}
	}
}

void Field::RemoveFactory(Factory& factory) {
	for (Cell& cell : cells_) {
		if (cell.GetFactory() == &factory) {
			cell.SetFactory(nullptr);
		}
	}
	for (auto it = factories_.begin(); it != factories_.end(); ++it) {
		if (&*it == &factory) {
			factories_.erase(it);
			return;
		}
	}
}

bool Field::AddRobotNear(const Factory& factory, const Robot& robot) {
	int index = FindIndex(factory);
	int factory_x = index % width_;
	int factory_y = index / width_;
	for (int y = factory_y - 1; y <= factory_y + Factory::kSize; ++y) {
		for (int x = factory_x - 1; x <= factory_x + Factory::kSize; ++x) {
			if (IsFree(x, y)) {
				AddRobot(robot, x, y);
				return true;
			}
		}
	}
	return false;
}

Factory* Field::GetFactoryAt(int x, int y) const {
	if (!Contains(x, y)) {
		return nullptr;
	}
	return cells_[ToIndex(x, y)].GetFactory();
}

std::vector<Factory*> Field::GetFactories() const {
	std::vector<Factory*> factories;
	for (const Cell& cell : cells_) {
		Factory* factory = cell.GetFactory();
		if (factory != nullptr && std::find(factories.begin(), factories.end(),
		                                    factory) == factories.end()) {
			factories.push_back(factory);
		}
	}
	return factories;
}

int Field::ToIndex(int x, int y) const { return y * width_ + x; }

int Field::FindIndex(const Robot& robot) const {
	for (int i = 0; i < static_cast<int>(cells_.size()); ++i) {
		if (cells_[i].GetRobot() == &robot) {
			return i;
		}
	}
	throw std::invalid_argument("robot is not on the field");
}

int Field::FindIndex(const Factory& factory) const {
	for (int i = 0; i < static_cast<int>(cells_.size()); ++i) {
		if (cells_[i].GetFactory() == &factory) {
			return i;
		}
	}
	throw std::invalid_argument("factory is not on the field");
}

bool Field::HasObstacleAround(int x, int y) const {
	for (int dy = -1; dy <= 1; ++dy) {
		for (int dx = -1; dx <= 1; ++dx) {
			int near_x = x + dx;
			int near_y = y + dy;
			if (Contains(near_x, near_y) &&
			    (!IsPassable(near_x, near_y) ||
			     GetFactoryAt(near_x, near_y) != nullptr)) {
				return true;
			}
		}
	}
	return false;
}
