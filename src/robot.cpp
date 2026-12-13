#include "robot.h"

#include <cstdlib>
#include <stdexcept>

Robot::Robot(Team team, int max_health, int max_energy, int attack, int vision,
             int speed)
    : team_(team),
      health_(max_health),
      energy_(max_energy),
      attack_(attack),
      vision_(vision),
      speed_(speed),
      rank_(0),
      experience_(0) {
	if (attack <= 0) {
		throw std::invalid_argument("attack must be positive");
	}
	if (vision < 0) {
		throw std::invalid_argument("vision must be non-negative");
	}
	if (speed <= 0) {
		throw std::invalid_argument("speed must be positive");
	}
}

Robot::Team Robot::GetTeam() const { return team_; }

bool Robot::IsEnemy() const { return team_ == Team::kEnemy; }

const BoundedValue& Robot::GetHealth() const { return health_; }

const BoundedValue& Robot::GetEnergy() const { return energy_; }

int Robot::GetAttack() const { return attack_ + statuses_.GetAttackBonus(); }

int Robot::GetSpeed() const { return speed_; }

int Robot::GetRank() const { return rank_; }

int Robot::GetExperience() const { return experience_; }

int Robot::GetExperienceToRankUp() const { return 7 + 2 * rank_; }

bool Robot::IsAlive() const { return !health_.IsEmpty(); }

bool Robot::IsInRange(int x, int y, int range) const {
	return std::abs(x - x_) <= range && std::abs(y - y_) <= range;
}

bool Robot::CanSee(int x, int y) const { return IsInRange(x, y, vision_); }

int Robot::GetX() const { return x_; }

int Robot::GetY() const { return y_; }

void Robot::SetPosition(int x, int y) {
	x_ = x;
	y_ = y;
}

void Robot::InteractWith(Robot& other) {
	if (other.team_ == team_) {
		other.Heal(kHealAmount);
	} else {
		other.TakeDamage(GetAttack());
	}
}

void Robot::TakeDamage(int damage) {
	health_.Decrease(statuses_.AbsorbDamage(damage));
}

void Robot::Heal(int amount) { health_.Increase(amount); }

bool Robot::SpendEnergy(int amount) {
	if (amount > energy_.GetCurrent()) {
		return false;
	}
	energy_.Decrease(amount);
	return true;
}

void Robot::RestoreEnergy(int amount) { energy_.Increase(amount); }

void Robot::EndTurn() {
	RestoreEnergy(kEnergyPerTurn);
	int damage = statuses_.EndTurn();
	if (damage > 0) {
		TakeDamage(damage);
	}
}

void Robot::AddExperience(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("experience must be non-negative");
	}
	experience_ += amount;
	while (experience_ >= GetExperienceToRankUp()) {
		experience_ -= GetExperienceToRankUp();
		RankUp();
	}
}

void Robot::StartAtRank(int rank) {
	if (rank < rank_) {
		throw std::invalid_argument("rank cannot decrease");
	}
	int levels = rank - rank_;
	rank_ = rank;
	health_.RaiseMaximum(levels * kHealthPerRank);
	energy_.RaiseMaximum(levels * kEnergyPerRank);
	attack_ += levels * kAttackPerRank;
}

void Robot::PrepareNextLevel(bool keep_statuses) {
	RestoreEnergy(energy_.GetMaximum() - energy_.GetCurrent());
	if (!keep_statuses) {
		statuses_ = StatusSet();
	}
}

void Robot::RankUp() {
	++rank_;
	health_.RaiseMaximum(kHealthPerRank);
	energy_.RaiseMaximum(kEnergyPerRank);
	attack_ += kAttackPerRank;
}

void Robot::AddAbility(const Ability& ability) { abilities_.Add(ability); }

AbilitySet& Robot::GetAbilities() { return abilities_; }

const AbilitySet& Robot::GetAbilities() const { return abilities_; }

void Robot::AddStatus(const Status& status) { statuses_.Add(status); }

const StatusSet& Robot::GetStatuses() const { return statuses_; }

bool Robot::CanMove() const { return !statuses_.BlocksMove(); }

bool Robot::TryBlockAbility() { return statuses_.TryBlockAbility(); }

std::shared_ptr<Item> Robot::TakeItem() { return statuses_.TakeItem(); }
