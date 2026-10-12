#include "Weapon.h"

rmn::Weapon::Weapon()
{
}

rmn::Weapon::Weapon(std::string _name, float _damage, float _range, float _rtime, Beam* _beam)
{
	name = _name;
	damage = _damage;
	range_sqared = _range*_range;
	reload_time = _rtime;
	last_fired = 0;
	beam = _beam->Clone();
}

rmn::Weapon::~Weapon()
{
	//note to self, nie robic -> delete beam;
}

rmn::Weapon* rmn::Weapon::Clone()
{
	rmn::Weapon* wep = new rmn::Weapon(*this);
	wep->assign_beam(beam);
	return wep;
}

#include <iostream>
void rmn::Weapon::print_debug_info()
{
	std::cout << "weapon debug info " << beam << '\n';
}

void rmn::Weapon::assign_beam(Beam* _beam)
{
	beam = _beam->Clone();
}

void rmn::Weapon::assign_owner(rmn::Entity* _owner)
{
	owner = _owner;
}

#include <iostream>

bool rmn::Weapon::fire_at_target(rmn::Vect2 pos, std::weak_ptr<Entity> ptr)
{
	auto tgt = ptr.lock();
	//std::cout << "fire mission recieved\n";
	if(GetTime() < last_fired + reload_time || tgt == nullptr)
	{
		return false;
	}
	std::cout << "BANG\n";
	last_fired = GetTime();
	Renderer::Instance()->Conjure_beam(beam, pos, tgt->get_position());
	return tgt->recieve_damage(damage);
}


bool rmn::Weapon::is_target_in_range(rmn::Vect2 pos, std::weak_ptr<Entity> ptr)
{
	auto tgt = ptr.lock();
	if((pos - tgt->get_position()).sqr_magnitude() <= range_sqared)
	{
		return true;
	}
	return false;
}