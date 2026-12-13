#include "save_file.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>

#include "area_strike.h"
#include "attack_boost.h"
#include "burning.h"
#include "energy_cell.h"
#include "fixed_levels.h"
#include "heal.h"
#include "health_kit.h"
#include "item_pickup.h"
#include "long_strike.h"
#include "overload.h"
#include "rage.h"
#include "shield.h"
#include "slow.h"
#include "teleport.h"

int SaveFile::ReadInt(std::istream& input, int minimum, int maximum) const {
	int value = 0;
	if (!(input >> value) || value < minimum || value > maximum) {
		throw std::runtime_error("Invalid number in save file");
	}
	return value;
}

void SaveFile::WriteItem(std::ostream& out, const Item& item) const {
	if (dynamic_cast<const HealthKit*>(&item)) out << "health ";
	else if (dynamic_cast<const EnergyCell*>(&item)) out << "energy ";
	else if (dynamic_cast<const AttackBoost*>(&item)) out << "attack ";
	else throw std::runtime_error("Unknown item");
}

std::shared_ptr<Item> SaveFile::ReadItem(std::istream& input) const {
	std::string kind;
	input >> kind;
	if (kind == "health") return std::make_shared<HealthKit>();
	if (kind == "energy") return std::make_shared<EnergyCell>();
	if (kind == "attack") return std::make_shared<AttackBoost>();
	throw std::runtime_error("Invalid item in save file");
}

void SaveFile::WriteAbility(std::ostream& out, const Ability& ability) const {
	if (auto* heal = dynamic_cast<const Heal*>(&ability)) out << "heal " << heal->amount_;
	else if (auto* area = dynamic_cast<const AreaStrike*>(&ability)) out << "area " << area->radius_;
	else if (auto* strike = dynamic_cast<const LongStrike*>(&ability)) out << "strike " << strike->damage_;
	else if (auto* teleport = dynamic_cast<const Teleport*>(&ability)) out << "teleport " << teleport->energy_cost_;
	else throw std::runtime_error("Unknown ability");
	out << '\n';
}

std::shared_ptr<Ability> SaveFile::ReadAbility(std::istream& input) const {
	std::string kind;
	input >> kind;
	if (kind == "heal") {
		auto ability = std::make_shared<Heal>();
		ability->amount_ = ReadInt(input, 20, kMaxValue);
		return ability;
	}
	if (kind == "area") {
		auto ability = std::make_shared<AreaStrike>();
		ability->radius_ = ReadInt(input, 1, kMaxValue);
		return ability;
	}
	if (kind == "strike") {
		auto ability = std::make_shared<LongStrike>();
		ability->damage_ = ReadInt(input, 15, kMaxValue);
		return ability;
	}
	if (kind == "teleport") {
		auto ability = std::make_shared<Teleport>();
		ability->energy_cost_ = ReadInt(input, Teleport::kMinEnergyCost, 20);
		if (ability->energy_cost_ % Teleport::kCostUpgrade != 0) {
			throw std::runtime_error("Invalid teleport cost");
		}
		return ability;
	}
	throw std::runtime_error("Invalid ability in save file");
}

void SaveFile::WriteStatus(std::ostream& out, const Status& status) const {
	if (auto* slow = dynamic_cast<const Slow*>(&status)) {
		out << "slow " << slow->GetValue() << ' ' << slow->just_applied_;
	} else if (dynamic_cast<const Burning*>(&status)) {
		out << "burn " << status.GetValue();
	} else if (dynamic_cast<const Overload*>(&status)) {
		out << "overload";
	} else if (dynamic_cast<const Shield*>(&status)) {
		out << "shield " << status.GetValue();
	} else if (auto* rage = dynamic_cast<const Rage*>(&status)) {
		out << "rage " << rage->GetValue() << ' ' << rage->GetAttackBonus();
	} else if (auto* pickup = dynamic_cast<const ItemPickup*>(&status)) {
		out << "items " << pickup->GetValue() << ' ';
		for (const auto& item : pickup->items_) WriteItem(out, *item);
	} else {
		throw std::runtime_error("Unknown status");
	}
	out << '\n';
}

std::shared_ptr<Status> SaveFile::ReadStatus(std::istream& input) const {
	std::string kind;
	input >> kind;
	if (kind == "slow") {
		auto status = std::make_shared<Slow>(ReadInt(input, 1, kMaxValue));
		status->just_applied_ = ReadInt(input, 0, 1) != 0;
		return status;
	}
	if (kind == "burn") return std::make_shared<Burning>(ReadInt(input, 1, kMaxValue));
	if (kind == "overload") return std::make_shared<Overload>();
	if (kind == "shield") return std::make_shared<Shield>(ReadInt(input, 1, kMaxValue));
	if (kind == "rage") {
		int turns = ReadInt(input, 1, kMaxValue);
		return std::make_shared<Rage>(turns, ReadInt(input, 1, kMaxValue));
	}
	if (kind == "items") {
		int count = ReadInt(input, 1, Field::kMaxSize * Field::kMaxSize);
		auto pickup = std::make_shared<ItemPickup>(*ReadItem(input));
		for (int i = 1; i < count; ++i) pickup->items_.push_back(ReadItem(input));
		return pickup;
	}
	throw std::runtime_error("Invalid status in save file");
}

void SaveFile::WriteRobot(std::ostream& out, const Robot& robot) const {
	out << robot.IsEnemy() << ' ' << robot.GetX() << ' ' << robot.GetY() << ' '
	    << robot.health_.GetMaximum() << ' ' << robot.health_.GetCurrent() << ' '
	    << robot.energy_.GetMaximum() << ' ' << robot.energy_.GetCurrent() << ' '
	    << robot.attack_ << ' ' << robot.vision_ << ' ' << robot.speed_ << ' '
	    << robot.rank_ << ' ' << robot.experience_ << '\n';
	out << robot.abilities_.GetCount() << '\n';
	for (int i = 0; i < robot.abilities_.GetCount(); ++i) {
		WriteAbility(out, robot.abilities_.Get(i));
	}
	out << robot.statuses_.GetCount() << '\n';
	for (int i = 0; i < robot.statuses_.GetCount(); ++i) {
		WriteStatus(out, robot.statuses_.Get(i));
	}
}

Robot SaveFile::ReadRobot(std::istream& input) const {
	auto team = ReadInt(input, 0, 1) ? Robot::Team::kEnemy : Robot::Team::kPlayer;
	int x = ReadInt(input, 0, Field::kMaxSize - 1);
	int y = ReadInt(input, 0, Field::kMaxSize - 1);
	int max_health = ReadInt(input, 1, kMaxValue);
	int health = ReadInt(input, 1, max_health);
	int max_energy = ReadInt(input, 1, kMaxValue);
	int energy = ReadInt(input, 0, max_energy);
	int attack = ReadInt(input, 1, kMaxValue);
	int vision = ReadInt(input, 0, Field::kMaxSize);
	int speed = ReadInt(input, 1, Field::kMaxSize);
	Robot robot(team, max_health, max_energy, attack, vision, speed);
	robot.SetPosition(x, y);
	robot.health_.Decrease(max_health - health);
	robot.SpendEnergy(max_energy - energy);
	robot.rank_ = ReadInt(input, 0, kMaxValue / 15);
	robot.experience_ = ReadInt(input, 0, robot.GetExperienceToRankUp() - 1);
	int abilities = ReadInt(input, 0, 4);
	for (int i = 0; i < abilities; ++i) {
		auto ability = ReadAbility(input);
		if (robot.abilities_.Find(ability->GetName())) {
			throw std::runtime_error("Duplicate ability");
		}
		robot.AddAbility(*ability);
	}
	int statuses = ReadInt(input, 0, 6);
	for (int i = 0; i < statuses; ++i) {
		auto status = ReadStatus(input);
		robot.AddStatus(*status);
		if (robot.GetStatuses().GetCount() != i + 1) {
			throw std::runtime_error("Duplicate status");
		}
	}
	return robot;
}

void SaveFile::Write(const BattleState& state) const {
	std::string temporary = path_ + ".tmp";
	try {
		std::ofstream out(temporary, std::ios::trunc);
		if (!out) throw std::runtime_error("Cannot open save file for writing");
		out << "OOP_LETI_SAVE 1\n" << static_cast<int>(state.mode) << ' '
		    << static_cast<int>(state.difficulty) << ' ' << state.modifiers << ' '
		    << state.level << ' ' << state.turn << ' ' << state.ability_used << '\n'
		    << state.random << '\n';
		const Field& field = *state.field;
		out << field.width_ << ' ' << field.height_ << '\n';
		for (int y = 0; y < field.height_; ++y) {
			for (int x = 0; x < field.width_; ++x) {
				const Cell& cell = field.cells_[field.ToIndex(x, y)];
				out << cell.IsPassable() << ' ' << cell.GetDifficulty() << ' '
				    << state.fog->IsKnownWall(x, y) << ' '
				    << state.fog->IsKnownFactory(x, y) << ' '
				    << cell.GetStatusCount() << '\n';
				for (int i = 0; i < cell.GetStatusCount(); ++i) {
					WriteStatus(out, cell.GetStatus(i));
				}
			}
		}
		out << field.robots_.size() << '\n';
		for (const Robot& robot : field.robots_) WriteRobot(out, robot);
		out << field.factories_.size() << '\n';
		for (const Factory& factory : field.factories_) {
			out << factory.GetX() << ' ' << factory.GetY() << ' '
			    << factory.production_period_ << ' ' << factory.turns_until_production_ << ' '
			    << factory.health_.GetMaximum() << ' ' << factory.health_.GetCurrent() << '\n';
			WriteRobot(out, factory.product_);
		}
		out << state.inventory.GetCount() << '\n';
		for (int i = 0; i < state.inventory.GetCount(); ++i) WriteItem(out, state.inventory.Get(i));
		out << "\nEND\n";
		out.close();
		if (!out) throw std::runtime_error("Cannot finish writing save file");
		std::filesystem::rename(temporary, path_);
	} catch (...) {
		std::error_code error;
		std::filesystem::remove(temporary, error);
		throw;
	}
}

std::unique_ptr<BattleState> SaveFile::Read() const {
	std::ifstream input(path_);
	if (!input) throw std::runtime_error("Cannot open save file");
	std::string marker;
	input >> marker;
	if (marker != "OOP_LETI_SAVE" || ReadInt(input, 1, 1) != 1) {
		throw std::runtime_error("Invalid save format");
	}
	auto state = std::make_unique<BattleState>(std::mt19937{});
	state->mode = static_cast<BattleState::Mode>(ReadInt(input, 0, 2));
	state->difficulty = static_cast<BattleState::Difficulty>(ReadInt(input, 0, 2));
	state->modifiers = ReadInt(input, 0, 15);
	state->level = ReadInt(input, 1, kMaxValue / 15);
	if ((state->mode == BattleState::Mode::kFixed && state->level > FixedLevels::kCount) ||
	    (state->mode == BattleState::Mode::kRandom && state->level > BattleState::kRandomLevelCount)) {
		throw std::runtime_error("Invalid level in save");
	}
	state->turn = ReadInt(input, 1, kMaxValue);
	state->ability_used = ReadInt(input, 0, 1) != 0;
	if (!(input >> state->random)) throw std::runtime_error("Invalid random state");

	int width = ReadInt(input, Field::kMinSize, Field::kMaxSize);
	int height = ReadInt(input, Field::kMinSize, Field::kMaxSize);
	state->field = std::make_unique<Field>(width, height, state->random);
	state->fog = std::make_unique<FogOfWar>(width, height);
	Field& field = *state->field;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			bool passable = ReadInt(input, 0, 1) != 0;
			int difficulty = ReadInt(input, 0, Field::kSwamp);
			field.SetTerrain(x, y, passable, difficulty);
			state->fog->known_walls_[y][x] = ReadInt(input, 0, 1) != 0;
			state->fog->known_factories_[y][x] = ReadInt(input, 0, 1) != 0;
			int statuses = ReadInt(input, 0, 2);
			for (int i = 0; i < statuses; ++i) field.AddCellStatus(x, y, *ReadStatus(input));
		}
	}
	int robots = ReadInt(input, 1, width * height);
	for (int i = 0; i < robots; ++i) {
		Robot robot = ReadRobot(input);
		field.AddRobot(robot, robot.GetX(), robot.GetY());
	}
	if (!field.GetPlayer()) throw std::runtime_error("Save is missing the player");
	int factories = ReadInt(input, 0, width * height / 4);
	for (int i = 0; i < factories; ++i) {
		int x = ReadInt(input, 0, width - Factory::kSize);
		int y = ReadInt(input, 0, height - Factory::kSize);
		int period = ReadInt(input, 1, kMaxValue);
		int remaining = ReadInt(input, 1, period);
		int maximum = ReadInt(input, 1, kMaxValue);
		int health = ReadInt(input, 1, maximum);
		Factory factory(period, maximum, ReadRobot(input));
		factory.turns_until_production_ = remaining;
		factory.TakeDamage(maximum - health);
		field.AddFactory(factory, x, y);
	}
	int items = ReadInt(input, 0, Inventory::kCapacity);
	for (int i = 0; i < items; ++i) state->inventory.Add(*ReadItem(input));
	std::string extra;
	if (!(input >> marker) || marker != "END" || input >> extra || !input.eof()) {
		throw std::runtime_error("Invalid end of save file");
	}
	return state;
}
