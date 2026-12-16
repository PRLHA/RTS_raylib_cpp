#pragma once

#include "Entity.h"

namespace rmn
{

class Building : public Entity
{
public:
	Building();
	~Building();
	
	Building* Clone() const;
	
	
	int my_type();
	
	void update(float delta_time);
	bool recieve_damage(int damage);
	void death();
	void new_orders(Order* order);
	void set_position(Vect2 new_position);
	Vect2 get_position() const;
	
	void set_max_hp(int _max_hp);
	void set_hp(int _hp);
	
	int get_max_hp()
	{
		return max_hp;
	}
	
	int get_hp()
	{
		return hp;
	}
	
	bool get_is_dead()
	{
		return is_allready_dead;
	}
	
	std::string get_my_anim() const
	{
		return my_anim;
	}
	
	void set_my_anim(std::string _anim)
	{
		my_anim = _anim;
	}
	
	std::string get_tech_req()
	{
		return tech_req;
	}
	
	void set_tech_req(std::string _tech_req)
	{
		tech_req = _tech_req;
	}
	
	int get_price_per()
	{
		return price_per;
	}
	
	void set_price_per(int _price_per)
	{
		price_per = _price_per;
	}
	
	void set_is_selected(bool _is_selected, bool single_click_select = false)
	{
		//nie zaznaczamy budynkow;
		if(single_click_select)
		{
			is_selected = _is_selected;
		}
		else if (_is_selected == false)
		{
			is_selected = false;
		}
	}
	
	int get_is_selected()
	{
		return is_selected;
	}
	
	float get_anim_time()
	{
		return anim_time;
	}
	
	int get_anim_condition()
	{
		return anim_cond;
	}
	
	 Vect2 get_direction()
	 {
		 return Vect2(-1, 1);
	 }
};

}

