#include "Supply_unit.h"

rmn::Supply_unit::Supply_unit()
{
}

rmn::Supply_unit::~Supply_unit()
{
}

rmn::Supply_unit* rmn::Supply_unit::Clone() const
{
	return new Supply_unit(*this);
}

void rmn::Supply_unit::update(float delta_time)
{
	time_to_heal -= delta_time;
	heal_if_time(5.0f, 4.0f, 15);
	rmn::Unit::update(delta_time);
}

void rmn::Supply_unit::heal_if_time(float range, float reload_time, int heald_amt)
{
	if(time_to_heal > 0)
	{
		return;
	}
	time_to_heal += reload_time;
	Entity_manager::Instance()->Damage_allied_in_area(position, -heald_amt, range, owner_id);
	return;
}