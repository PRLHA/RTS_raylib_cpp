#pragma once

#include "Entity.h"
#include "Weapon.h"
#include <vector>
#include <memory>

namespace rmn
{

/// \brief klasa jednostek. Wszystko co jezdzi/chodzi po mapie
class Unit : public Entity
{
private:
	void sight() {};
	virtual std::vector<Vect2> aquire_path(Vect2 pos_from, Vect2 pos_to);
	
	Order current_orders;
	float speed;
	
	std::vector<Vect2> current_path;
	size_t current_target_index = 0;
	Vect2 direction;
	std::unique_ptr<Weapon> weapon;
	
	Vect2 assault_pos;
	bool commencing_assault = false;
	
	bool scan_if_time(std::weak_ptr<Entity> &threat, float range);
	float time_to_scan;
public:
	Unit();
	~Unit();
	Unit(Unit const& other) : Entity(other), current_orders(other.current_orders), speed(other.speed), current_path(other.current_path),
		current_target_index(other.current_target_index), direction(other.direction), weapon(other.weapon->Clone()), 
		assault_pos(other.assault_pos), commencing_assault(other.commencing_assault), time_to_scan(other.time_to_scan) {}
    Unit(Unit && other) = default;
	
	Unit* Clone() const;//slowko dnia: "covariant return type"
	
	int my_type();
	
	void update(float delta_time);
	bool recieve_damage(int damage);
	void death();
	void new_orders(Order* order);
	void set_position(Vect2 new_position);
	Vect2 get_position() const;
	
	void set_max_hp(int _max_hp);
	void set_hp(int _hp);
	void set_speed(float _speed);
	
	bool MoveAlongPath(const std::vector<Vect2>& path, float delta);
	
	
	void assignWeapon(Weapon& _weapon);
	
	virtual bool fire_weapon(rmn::Vect2 pos, std::weak_ptr<Entity> tgt);
	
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
		is_selected = _is_selected;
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
		 return direction;
	}
	
	double randMToN(double M, double N) //<- zrodlo funkcji - stack overflow
	{
		return M + (rand() / ( RAND_MAX / (N-M) ) ) ;  
	}
	
	Order get_current_orders()
	{
		return current_orders;
	}
};

}
