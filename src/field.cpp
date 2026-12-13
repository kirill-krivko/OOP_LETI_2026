#include "field.h"

#include <stdexcept>
#include <vector>

#include "item_pickup.h"

Field::Field(int width, int height, std::mt19937& random)
    : width_(width), height_(height), random_(random) {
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

void Field::SetTerrain(int x, int y, bool passable, int difficulty) {
	if (!IsFree(x, y) || difficulty < 0 || difficulty > kSwamp) {
		throw std::invalid_argument("invalid terrain cell");
	}
	Cell& cell = cells_[ToIndex(x, y)];
	cell.SetPassable(passable);
	cell.SetDifficulty(difficulty);
}

void Field::AddCellStatus(int x, int y, const Status& status) {
	if (!IsPassable(x, y) || GetFactoryAt(x, y) != nullptr) {
		throw std::invalid_argument("invalid status cell");
	}
	cells_[ToIndex(x, y)].AddStatus(status);
}

void Field::GenerateWalls(double wall_chance) {
	std::bernoulli_distribution is_wall(wall_chance);
	for (int y = 0; y < height_; ++y) {
		for (int x = 0; x < width_; ++x) {
			if (is_wall(random_) && IsFree(x, y) && !HasObstacleAround(x, y)) {
				cells_[ToIndex(x, y)].SetPassable(false);
			}
		}
	}
}

void Field::GenerateTerrain(double grass_chance, double swamp_chance) {
	std::uniform_real_distribution<double> roll(0.0, 1.0);
	for (Cell& cell : cells_) {
		double value = roll(random_);
		if (value < swamp_chance) {
			cell.SetDifficulty(kSwamp);
		} else if (value < swamp_chance + grass_chance) {
			cell.SetDifficulty(kGrass);
		}
	}
}

void Field::GenerateStatuses(const StatusFactory& factory, double one_chance,
                             double two_chance) {
	if (two_chance > one_chance) {
		throw std::invalid_argument("two statuses must be rarer than one");
	}
	std::uniform_real_distribution<double> roll(0.0, 1.0);
	for (Cell& cell : cells_) {
		if (!cell.IsPassable() || cell.GetFactory() != nullptr) {
			continue;
		}
		double value = roll(random_);
		int count = 0;
		if (value < two_chance) {
			count = 2;
		} else if (value < two_chance + one_chance) {
			count = 1;
		}
		for (int i = 0; i < count; ++i) {
			cell.AddStatus(*factory.CreateRandom(random_));
		}
	}
}

bool Field::HasStatuses(int x, int y) const {
	return Contains(x, y) && cells_[ToIndex(x, y)].GetStatusCount() > 0;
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
	added->SetPosition(x, y);
	cells_[ToIndex(x, y)].SetRobot(added);
	if (is_player) {
		player_ = added;
	}
}

void Field::RemoveRobot(Robot& robot) {
	cells_[ToIndex(robot.GetX(), robot.GetY())].SetRobot(nullptr);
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
	cells_[ToIndex(robot.GetX(), robot.GetY())].SetRobot(nullptr);
	cells_[ToIndex(x, y)].SetRobot(&robot);
	robot.SetPosition(x, y);
	ApplyCellStatuses(robot);
}

Robot* Field::GetRobotAt(int x, int y) const {
	if (!Contains(x, y)) {
		return nullptr;
	}
	return cells_[ToIndex(x, y)].GetRobot();
}

Robot* Field::GetPlayer() const { return player_; }

std::vector<Robot*> Field::GetEnemies() {
	std::vector<Robot*> enemies;
	for (Robot& robot : robots_) {
		if (robot.IsEnemy()) {
			enemies.push_back(&robot);
		}
	}
	return enemies;
}

int Field::GetEnemyCount() const {
	int count = static_cast<int>(robots_.size());
	if (player_ != nullptr) {
		--count;
	}
	return count;
}

void Field::AddFactory(const Factory& factory, int x, int y) {
	if (!IsFreeArea(x, y, Factory::kSize)) {
		throw std::invalid_argument("factory area is not free");
	}
	for (int dy = 0; dy < Factory::kSize; ++dy) {
		for (int dx = 0; dx < Factory::kSize; ++dx) {
			if (HasStatuses(x + dx, y + dy)) {
				throw std::invalid_argument("factory overlaps a status cell");
			}
		}
	}
	factories_.push_back(factory);
	Factory* added = &factories_.back();
	added->SetPosition(x, y);
	for (int dy = 0; dy < Factory::kSize; ++dy) {
		for (int dx = 0; dx < Factory::kSize; ++dx) {
			cells_[ToIndex(x + dx, y + dy)].SetFactory(added);
		}
	}
}

void Field::RemoveFactory(Factory& factory) {
	int x = factory.GetX();
	int y = factory.GetY();
	for (int dy = 0; dy < Factory::kSize; ++dy) {
		for (int dx = 0; dx < Factory::kSize; ++dx) {
			cells_[ToIndex(x + dx, y + dy)].SetFactory(nullptr);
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
	int factory_x = factory.GetX();
	int factory_y = factory.GetY();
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

std::vector<Factory*> Field::GetFactories() {
	std::vector<Factory*> factories;
	for (Factory& factory : factories_) {
		factories.push_back(&factory);
	}
	return factories;
}

int Field::GetFactoryCount() const {
	return static_cast<int>(factories_.size());
}

int Field::ToIndex(int x, int y) const { return y * width_ + x; }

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

void Field::ApplyCellStatuses(Robot& robot) {
	Cell& cell = cells_[ToIndex(robot.GetX(), robot.GetY())];
	std::vector<int> applied;
	for (int i = 0; i < cell.GetStatusCount(); ++i) {
		const Status& status = cell.GetStatus(i);
		if (robot.IsEnemy() && dynamic_cast<const ItemPickup*>(&status) != nullptr) {
			continue;
		}
		robot.AddStatus(status);
		applied.push_back(i);
	}
	if (applied.empty()) {
		return;
	}
	std::uniform_int_distribution<int> pick(0, static_cast<int>(applied.size()) - 1);
	cell.RemoveStatus(applied[pick(random_)]);
}
