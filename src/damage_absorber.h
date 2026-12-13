#ifndef DAMAGE_ABSORBER_H_
#define DAMAGE_ABSORBER_H_

class DamageAbsorber {
public:
	virtual ~DamageAbsorber() = default;
	virtual int AbsorbDamage(int damage) = 0;
};

#endif
