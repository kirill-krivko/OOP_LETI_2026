#ifndef SHIELD_H_
#define SHIELD_H_

#include "status.h"
#include "damage_absorber.h"
#include "stackable_status.h"

class Shield : public Status, public StackableStatus, public DamageAbsorber {
public:
	explicit Shield(int amount);

	std::string GetName() const override;
	int GetValue() const override;
	std::shared_ptr<Status> Clone() const override;
	void Stack(const Status& other) override;

	int AbsorbDamage(int damage) override;
	bool IsExpired() const override;

private:
	int amount_;
};

#endif
