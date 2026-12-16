#pragma once
#include "Building.h"

namespace rmn
{

///\brief budynek ktory co kilka sekund przyznaje wlascicielowi fundusze
class Resource_maker : public Building
{
public:
	Resource_maker();
	~Resource_maker();
	
	Resource_maker* Clone() const;
	
	void update(float delta_time);
	
	float get_anim_time()
	{
		return anim_time;
	}
};

}

