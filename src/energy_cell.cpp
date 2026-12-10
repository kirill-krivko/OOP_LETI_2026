#include "energy_cell.h"

#include "robot.h"

std::string EnergyCell::GetName() const { return "Energy cell"; }

std::string EnergyCell::GetDescription() const {
	return "restores " + std::to_string(kEnergy) + " energy";
}

void EnergyCell::Use(Robot& robot) const { robot.RestoreEnergy(kEnergy); }

std::shared_ptr<Item> EnergyCell::Clone() const {
	return std::make_shared<EnergyCell>(*this);
}
