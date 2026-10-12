#include "Resource_maker.h"
#include "Game_manager.h"

rmn::Resource_maker::Resource_maker()
{
	anim_time = 0.0f;
}

rmn::Resource_maker::~Resource_maker()
{
}

void rmn::Resource_maker::update(float delta_time)
{
	anim_time += delta_time*6;
	if(anim_time > 6*8.0f)
	{
		Game_manager::Instance()->Award_funds_to_player(50, owner_id);
		anim_time -= 6*8.0f;
	}
}

rmn::Resource_maker* rmn::Resource_maker::Clone() const
{
	return new Resource_maker(*this);
}