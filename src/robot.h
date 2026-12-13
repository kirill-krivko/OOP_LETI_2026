#ifndef ROBOT_H_
#define ROBOT_H_

#include "ability.h"
#include "ability_set.h"
#include "bounded_value.h"
#include "item.h"
#include "status.h"
#include "status_set.h"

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
	bool IsInRange(int x, int y, int range) const;
	bool CanSee(int x, int y) const;
	int GetX() const;
	int GetY() const;
	void SetPosition(int x, int y);

	void InteractWith(Robot& other);

	void TakeDamage(int damage);
	void Heal(int amount);

	bool SpendEnergy(int amount);
	void RestoreEnergy(int amount);
	void EndTurn();

	void AddExperience(int amount);
	void StartAtRank(int rank);
	void PrepareNextLevel(bool keep_statuses);

	void AddAbility(const Ability& ability);
	AbilitySet& GetAbilities();
	const AbilitySet& GetAbilities() const;

	void AddStatus(const Status& status);
	const StatusSet& GetStatuses() const;
	bool CanMove() const;
	bool TryBlockAbility();
	std::shared_ptr<Item> TakeItem();

private:
	friend class SaveFile;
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
	int x_ = 0;
	int y_ = 0;
	AbilitySet abilities_;
	StatusSet statuses_;
};

#endif
