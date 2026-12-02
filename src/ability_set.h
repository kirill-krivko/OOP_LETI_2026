#ifndef ABILITY_SET_H_
#define ABILITY_SET_H_

#include <memory>
#include <string>
#include <vector>

#include "ability.h"

class AbilitySet {
public:
	AbilitySet() = default;
	AbilitySet(const AbilitySet& other);
	AbilitySet& operator=(const AbilitySet& other);
	AbilitySet(AbilitySet&& other) = default;
	AbilitySet& operator=(AbilitySet&& other) = default;
	~AbilitySet() = default;

	void Add(const Ability& ability);
	Ability* Find(const std::string& name);
	int GetCount() const;
	Ability& Get(int index);
	const Ability& Get(int index) const;

private:
	void CheckIndex(int index) const;

	std::vector<std::shared_ptr<Ability>> abilities_;
};

#endif
