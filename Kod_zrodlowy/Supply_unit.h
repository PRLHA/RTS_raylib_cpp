#pragma once
#include "Unit.h"

namespace rmn
{

///\brief jednostka zdolna naprawiac inne
class Supply_unit : public Unit
{
private:
	void heal_if_time(float range, float reload_time, int heald_amt);
	float time_to_heal = 0.0f;
public:
	Supply_unit();
	~Supply_unit();

	Supply_unit* Clone() const;
	
	void update(float delta_time);
};

}

