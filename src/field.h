#ifndef FIELD_H_
#define FIELD_H_

#include <list>
#include <random>
#include <vector>

#include "cell.h"
#include "factory.h"
#include "robot.h"

class Field {
public:
	static constexpr int kMinSize = 5;
	static constexpr int kMaxSize = 40;
	static constexpr int kGrass = 1;
	static constexpr int kSwamp = 2;

	Field(int width, int height);

	Field(const Field&) = delete;
	Field& operator=(const Field&) = delete;

	int GetWidth() const;
	int GetHeight() const;
	bool Contains(int x, int y) const;
	bool IsPassable(int x, int y) const;
	bool IsFree(int x, int y) const;
	bool IsFreeArea(int x, int y, int size) const;

	void GenerateWalls(std::mt19937& random, double wall_chance);
	void GenerateTerrain(std::mt19937& random, double grass_chance,
	                     double swamp_chance);
	int GetDifficulty(int x, int y) const;
	int GetStepCost(int x, int y) const;

	void AddRobot(const Robot& robot, int x, int y);
	void RemoveRobot(Robot& robot);
	void MoveRobot(Robot& robot, int x, int y);

	int GetX(const Robot& robot) const;
	int GetY(const Robot& robot) const;
	Robot* GetRobotAt(int x, int y) const;
	Robot* GetPlayer() const;
	std::vector<Robot*> GetEnemies() const;

	void AddFactory(const Factory& factory, int x, int y);
	void RemoveFactory(Factory& factory);
	bool AddRobotNear(const Factory& factory, const Robot& robot);
	Factory* GetFactoryAt(int x, int y) const;
	std::vector<Factory*> GetFactories() const;

private:
	int ToIndex(int x, int y) const;
	int FindIndex(const Robot& robot) const;
	int FindIndex(const Factory& factory) const;
	bool HasObstacleAround(int x, int y) const;

	int width_;
	int height_;
	std::vector<Cell> cells_;
	std::list<Robot> robots_;
	std::list<Factory> factories_;
	Robot* player_ = nullptr;
};

#endif
