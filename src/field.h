#ifndef FIELD_H_
#define FIELD_H_

#include <list>
#include <random>
#include <vector>

#include "cell.h"
#include "factory.h"
#include "robot.h"
#include "status_factory.h"

class Field {
public:
	static constexpr int kMinSize = 5;
	static constexpr int kMaxSize = 40;
	static constexpr int kGrass = 1;
	static constexpr int kSwamp = 2;

	Field(int width, int height, std::mt19937& random);

	Field(const Field&) = delete;
	Field& operator=(const Field&) = delete;

	int GetWidth() const;
	int GetHeight() const;
	bool Contains(int x, int y) const;
	bool IsPassable(int x, int y) const;
	bool IsFree(int x, int y) const;
	bool IsFreeArea(int x, int y, int size) const;

	void SetTerrain(int x, int y, bool passable, int difficulty);
	void AddCellStatus(int x, int y, const Status& status);

	void GenerateWalls(double wall_chance);
	void GenerateTerrain(double grass_chance, double swamp_chance);
	void GenerateStatuses(const StatusFactory& factory, double one_chance,
	                      double two_chance);
	bool HasStatuses(int x, int y) const;
	int GetDifficulty(int x, int y) const;
	int GetStepCost(int x, int y) const;

	void AddRobot(const Robot& robot, int x, int y);
	void RemoveRobot(Robot& robot);
	void MoveRobot(Robot& robot, int x, int y);

	Robot* GetRobotAt(int x, int y) const;
	Robot* GetPlayer() const;
	std::vector<Robot*> GetEnemies();
	int GetEnemyCount() const;

	void AddFactory(const Factory& factory, int x, int y);
	void RemoveFactory(Factory& factory);
	bool AddRobotNear(const Factory& factory, const Robot& robot);
	Factory* GetFactoryAt(int x, int y) const;
	std::vector<Factory*> GetFactories();
	int GetFactoryCount() const;

private:
	friend class SaveFile;
	int ToIndex(int x, int y) const;
	bool HasObstacleAround(int x, int y) const;
	void ApplyCellStatuses(Robot& robot);

	int width_;
	int height_;
	std::mt19937& random_;
	std::vector<Cell> cells_;
	std::list<Robot> robots_;
	std::list<Factory> factories_;
	Robot* player_ = nullptr;
};

#endif
