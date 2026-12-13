#ifndef ATTACK_BONUS_H_
#define ATTACK_BONUS_H_

class AttackBonus {
public:
	virtual ~AttackBonus() = default;
	virtual int GetAttackBonus() const = 0;
};

#endif
