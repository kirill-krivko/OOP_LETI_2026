#ifndef SAVE_FILE_H_
#define SAVE_FILE_H_

#include <iosfwd>
#include <string>

#include "battle_state.h"

class SaveFile {
public:
	explicit SaveFile(std::string path) : path_(std::move(path)) {}
	void Write(const BattleState& state) const;
	std::unique_ptr<BattleState> Read() const;

private:
	int ReadInt(std::istream& input, int minimum, int maximum) const;
	void WriteRobot(std::ostream& out, const Robot& robot) const;
	Robot ReadRobot(std::istream& input) const;
	void WriteAbility(std::ostream& out, const Ability& ability) const;
	std::shared_ptr<Ability> ReadAbility(std::istream& input) const;
	void WriteStatus(std::ostream& out, const Status& status) const;
	std::shared_ptr<Status> ReadStatus(std::istream& input) const;
	void WriteItem(std::ostream& out, const Item& item) const;
	std::shared_ptr<Item> ReadItem(std::istream& input) const;

	static constexpr int kMaxValue = 1000000000;
	std::string path_;
};

#endif
