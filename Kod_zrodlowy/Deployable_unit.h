#pragma once
#include "Unit.h"


namespace rmn
{

///\brief jednostka ktora potrzebuje chwili aby sie rozstawic i rozpoczac ostrzal
class Deployable_unit : public Unit
{
private:
float deploy_time = 8.0f;
float deploy_progress = 0.0f;
bool fire_weapon(rmn::Vect2 pos, std::weak_ptr<Entity> tgt);
public:
	Deployable_unit();
	~Deployable_unit();
	Deployable_unit(Deployable_unit const& other) : Unit(other), deploy_time(other.deploy_time), deploy_progress(other.deploy_progress) {}
	Deployable_unit(Deployable_unit && other) = default;
	
	Deployable_unit* Clone() const;
	
	void update(float delta_time);
};

}

