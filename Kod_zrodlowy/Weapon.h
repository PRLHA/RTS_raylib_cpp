#pragma once
#include <memory>
#include "Entity.h"
#include "Renderer.h"
#include "Beam.h"
#include "raylib.h"

namespace rmn
{

///\brief klasa zawierajaca dane o zasiegu ataku, czasie przeladowania, obrazeniach na strzal i rodzaju promienia
class Weapon
{
public:
	Weapon();
	Weapon(std::string _name, float _damage, float _range, float _rtime, Beam* _beam);
	~Weapon();
	Weapon* Clone();
	
	bool fire_at_target(rmn::Vect2 pos, std::weak_ptr<Entity> ptr);
	bool is_target_in_range(rmn::Vect2 pos, std::weak_ptr<Entity> ptr);
	
	void assign_owner(Entity* _owner);
	void assign_beam(Beam* _beam);
	void print_debug_info();
	float get_range_sqr()
	{
		return range_sqared;
	}
	
	std::string name; // getter i setter bylyby lepsze, ale to jest potrzebne tylko na poczatku programu
private:
	float damage;
	float range_sqared;
	float reload_time;
	float last_fired;
	
	Entity* owner;
	Beam* beam;
};

}

