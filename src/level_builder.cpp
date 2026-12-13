#include "level_builder.h"

#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <vector>

#include "burning.h"
#include "heal.h"
#include "shield.h"
#include "slow.h"
#include "teleport.h"

void LevelBuilder::BeginField(BattleState& state, int width, int height) const {
	state.field = std::make_unique<Field>(width, height, state.random);
	state.fog = std::make_unique<FogOfWar>(width, height);
	state.turn = 1;
	state.ability_used = false;
}

Robot LevelBuilder::MakeEnemy(const BattleState& state) const {
	int difficulty = static_cast<int>(state.difficulty);
	Robot enemy(Robot::Team::kEnemy, 32 + 8 * difficulty, 20, 5 + 2 * difficulty, 3, 2);
	enemy.StartAtRank(state.level - 1 + (difficulty == 2 ? 1 : 0));
	return enemy;
}

void LevelBuilder::AddEnemy(BattleState& state, Robot enemy, int x, int y) const {
	enemy.AddAbility(*abilities_.CreateForEnemy(state.random));
	state.field->AddRobot(enemy, x, y);
}

void LevelBuilder::AddFactory(BattleState& state, const Robot& enemy,
                              int x, int y) const {
	state.field->AddFactory(Factory(10, 55 + std::min(state.level, 100000) * 5,
	                               enemy), x, y);
}

AbilityTarget LevelBuilder::FindFree(BattleState& state, int size) const {
	std::vector<AbilityTarget> cells;
	for (int y = 0; y < state.field->GetHeight(); ++y) {
		for (int x = 0; x < state.field->GetWidth(); ++x) {
			if (state.field->IsFreeArea(x, y, size)) {
				cells.push_back({x, y});
			}
		}
	}
	if (cells.empty()) throw std::runtime_error("No space on the level");
	std::uniform_int_distribution<std::size_t> pick(0, cells.size() - 1);
	return cells[pick(state.random)];
}

void LevelBuilder::BuildRandom(BattleState& state, const Robot& player) const {
	BeginField(state, 20, 12);
	Robot enemy = MakeEnemy(state);
	AbilityTarget factory = FindFree(state, Factory::kSize);
	AddFactory(state, enemy, factory.x, factory.y);
	state.field->GenerateWalls(0.20);
	state.field->GenerateTerrain(0.15, 0.07);
	AbilityTarget start = FindFree(state, 1);
	state.field->AddRobot(player, start.x, start.y);
	for (int i = 0; i < 4; ++i) {
		AbilityTarget cell = FindFree(state, 1);
		AddEnemy(state, enemy, cell.x, cell.y);
	}
	std::vector<AbilityTarget> cells;
	for (int y = 0; y < state.field->GetHeight(); ++y) {
		for (int x = 0; x < state.field->GetWidth(); ++x) {
			if (state.field->IsFree(x, y)) cells.push_back({x, y});
		}
	}
	std::shuffle(cells.begin(), cells.end(), state.random);
	int count = std::min(static_cast<int>(cells.size()), 12 + std::min(state.level, 1000) * 6);
	for (int i = 0; i < count; ++i) {
		state.field->AddCellStatus(cells[i].x, cells[i].y,
		                           *statuses_.CreateRandom(state.random));
	}
}

void LevelBuilder::BuildFixed(BattleState& state, const Robot& player) const {
	std::ifstream input("config/level" + std::to_string(state.level) + ".txt");
	int width = 0;
	int height = 0;
	if (!(input >> width >> height)) throw std::runtime_error("Cannot read level file");
	BeginField(state, width, height);
	Robot enemy = MakeEnemy(state);
	for (int y = 0; y < height; ++y) {
		std::string row;
		if (!(input >> row) || static_cast<int>(row.size()) != width) {
			throw std::runtime_error("Invalid row in level file");
		}
		for (int x = 0; x < width; ++x) {
			switch (row[x]) {
				case '.': break;
				case '#': state.field->SetTerrain(x, y, false, 0); break;
				case ',': state.field->SetTerrain(x, y, true, Field::kGrass); break;
				case '~': state.field->SetTerrain(x, y, true, Field::kSwamp); break;
				case '@': state.field->AddRobot(player, x, y); break;
				case 'E':
				case 'T': {
					Robot placed = enemy;
					if (row[x] == 'E') {
						placed.AddAbility(Heal());
					} else {
						placed.AddAbility(Teleport());
					}
					state.field->AddRobot(placed, x, y);
					break;
				}
				case 'F': AddFactory(state, enemy, x, y); break;
				case 'S': state.field->AddCellStatus(x, y, Slow(1)); break;
				case 'B': state.field->AddCellStatus(x, y, Burning(2)); break;
				case 'H': state.field->AddCellStatus(x, y, Shield(10)); break;
				default: throw std::runtime_error("Unknown symbol in level file");
			}
		}
	}
	std::string extra;
	if (input >> extra || !state.field->GetPlayer() ||
	    (state.field->GetEnemyCount() == 0 && state.field->GetFactoryCount() == 0)) {
		throw std::runtime_error("Invalid level file");
	}
}
