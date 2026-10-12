#include "Building.h"
#include "Entity_manager.h"
#include "Game_manager.h"
#include <memory>

#include "iostream"

rmn::Building::Building()
{
}

rmn::Building::~Building()
{
}

bool rmn::Building::recieve_damage(int damage)
{
	std::cout << "building " + name + " is recieving damage";
	hp -= damage;
	std::cout << " remaining hp = " << hp << '\n';
	if(hp <= 0)
	{
		std::cout << "STRUCTURE_LOST! " + name << '\n'; 
		is_allready_dead = true;
		death();
		
		std::weak_ptr<Entity> ptr;
		if(Game_manager::Instance()->get_any_player_technology(name, ptr, owner_id))
		{
			if(ptr.lock().get() == this)
			{
				std::cout << "PRIMARY BUILDING DESTROYED\n";
				Entity_manager::Instance()->Signal_primary_tech_lost(owner_id, name);
			}
		}
		
		return true;
	}
	else if(hp > max_hp)
	{
		hp = max_hp;
		return false;
	}
	return false;
}

void rmn::Building::death()
{
	Entity_manager::Instance()->Increment_entities_to_kill();
}

int rmn::Building::my_type()
{
	return 2;
}

rmn::Vect2 rmn::Building::get_position() const
{
	return position;
}

void rmn::Building::set_position(Vect2 new_position)
{
	position = new_position;
}

void rmn::Building::new_orders(Order* order)
{
	
}

void rmn::Building::update(float delta_time)
{
	return;
}

rmn::Building* rmn::Building::Clone() const
{
	return new Building(*this);
}

void rmn::Building::set_max_hp(int _max_hp)
{
	if(_max_hp < 0)
		return;
	max_hp = _max_hp;
	hp = _max_hp;
}

void rmn::Building::set_hp(int _hp)
{
	if(_hp > max_hp || _hp < 0)
		return;
	hp = _hp;
}