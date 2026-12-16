#include "Deployable_unit.h"

rmn::Deployable_unit::Deployable_unit()
{
}

rmn::Deployable_unit::~Deployable_unit()
{
}

rmn::Deployable_unit* rmn::Deployable_unit::Clone() const
{
	return new Deployable_unit(*this);
}

bool rmn::Deployable_unit::fire_weapon(rmn::Vect2 pos, std::weak_ptr<Entity> tgt)
{
	if(deploy_progress > deploy_time)
	{
		Unit::fire_weapon(pos, tgt);
	}
	return false;
}

void rmn::Deployable_unit::update(float delta_time)
{
	Unit::update(delta_time);
	Order ord = get_current_orders();
	if(ord.type == Order::ORDER_TYPE::HALT || ord.type == Order::ORDER_TYPE::ATTACK)
	{
		deploy_progress += delta_time;
	}
	else
	{
		deploy_progress = 0;
	}
	
	if(deploy_progress > deploy_time)
	{
		anim_cond = 2;
	}
}