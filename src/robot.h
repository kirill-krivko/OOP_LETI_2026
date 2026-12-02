#ifndef ROBOT_H_
#define ROBOT_H_

#include "bounded_value.h"

class Robot {
public:
	enum class Team { kPlayer, kEnemy };

	Robot(Team team, int max_health, int max_energy, int attack, int vision,
	      int speed);

	Team GetTeam() const;
	bool IsEnemy() const;
	const BoundedValue& GetHealth() const;
	const BoundedValue& GetEnergy() const;
	int GetAttack() const;
	int GetSpeed() const;
	int GetRank() const;
	int GetExperience() const;
	int GetExperienceToRankUp() const;
	bool IsAlive() const;
	bool CanSee(int dx, int dy) const;

	void InteractWith(Robot& other);

	void TakeDamage(int damage);
	void Heal(int amount);

	bool SpendEnergy(int amount);
	void RestoreEnergy();

	void AddExperience(int amount);

private:
	static constexpr int kHealAmount = 10;
	static constexpr int kEnergyPerTurn = 5;
	static constexpr int kHealthPerRank = 15;
	static constexpr int kEnergyPerRank = 10;
	static constexpr int kAttackPerRank = 3;

	void RankUp();

	Team team_;
	BoundedValue health_;
	BoundedValue energy_;
	int attack_;
	int vision_;
	int speed_;
	int rank_;
	int experience_;
};

#endif
