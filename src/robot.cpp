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

int Robot::GetAttack() const { return attack_; }

int Robot::GetSpeed() const { return speed_; }

int Robot::GetRank() const { return rank_; }

int Robot::GetExperience() const { return experience_; }

int Robot::GetExperienceToRankUp() const { return 7 + 2 * rank_; }

bool Robot::IsAlive() const { return !health_.IsEmpty(); }

bool Robot::CanSee(int dx, int dy) const {
	return std::abs(dx) <= vision_ && std::abs(dy) <= vision_;
}

void Robot::InteractWith(Robot& other) {
	if (other.team_ == team_) {
		other.Heal(kHealAmount);
	} else {
		other.TakeDamage(attack_);
	}
}

void Robot::TakeDamage(int damage) { health_.Decrease(damage); }

void Robot::Heal(int amount) { health_.Increase(amount); }

bool Robot::SpendEnergy(int amount) {
	if (amount > energy_.GetCurrent()) {
		return false;
	}
	energy_.Decrease(amount);
	return true;
}

void Robot::RestoreEnergy() { energy_.Increase(kEnergyPerTurn); }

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

void Robot::RankUp() {
	++rank_;
	health_.RaiseMaximum(kHealthPerRank);
	energy_.RaiseMaximum(kEnergyPerRank);
	attack_ += kAttackPerRank;
}
