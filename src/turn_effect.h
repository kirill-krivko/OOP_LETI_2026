#ifndef TURN_EFFECT_H_
#define TURN_EFFECT_H_

class TurnEffect {
public:
	virtual ~TurnEffect() = default;
	virtual int EndTurn() = 0;
};

#endif
