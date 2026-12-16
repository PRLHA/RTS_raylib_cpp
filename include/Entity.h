#pragma once
#include <string>
#include "Draw_Routines.h"
#include "Vect2.h"


#include "Order_fwd.h"
#include "Order.h"

namespace rmn
{

/// \brief klasa wirtualna. Uogolnienie wszystkich bytow na mapie.
class Entity
{
private:
	virtual void sight() {}
protected:
	Vect2 position;
	int hp;
	int max_hp;
	bool is_allready_dead = false;
	bool is_selected = false;
	std::string my_anim; ///< odpowiada stringowi w Renderer 
	std::string tech_req = ""; ///< co trzeba zbudowac, aby skonstruowac to Entity
	int price_per = 0; ///< ile placimy za sztuke
	//current_orders
	float anim_time = 0.0f;
	int anim_cond = 0;
public:
	Entity();
	virtual ~Entity() = default;
	Entity(Entity const& other) = default;
    Entity(Entity && other) = default;
	
	std::string name;
	unsigned short int owner_id;
	
	virtual Entity* Clone() const = 0;
	
	///\brief typ - budynek, czy jednostka
	virtual int my_type() = 0;
	
	///\brief aktualizacja poruszania sie, animacji, strzelania i AI
	virtual void update(float delta_time) = 0;
	
	///\brief otrzymaj uszkodzenia
	virtual bool recieve_damage(int damage) = 0;
	
	///\brief usun ta entity
	virtual void death() {}; //spaghetti continues!
	
	///\brief skasuj poprzednie rozkazy i wydaj nowe
	virtual void new_orders(Order* order) {};
	
	///\brief teleportuj jednostke do
	virtual void set_position(Vect2 new_position) {};
	virtual Vect2 get_position() const {return Vect2::zeros();};
	
	virtual void set_max_hp(int _max_hp) = 0;
	virtual void set_hp(int _hp) = 0;
	
	virtual int get_max_hp() = 0;
	virtual int get_hp() = 0;
	
	virtual bool get_is_dead() = 0;
	virtual std::string get_my_anim() const = 0;
	virtual void set_my_anim(std::string _anim) = 0;
	virtual std::string get_tech_req() = 0;
	virtual void set_tech_req(std::string _tech_req) = 0;
	virtual int get_price_per() = 0;
	virtual void set_price_per(int _price_per) = 0;
	
	virtual void set_is_selected(bool _is_selected, bool single_click_select = false) = 0;
	virtual int get_is_selected() = 0;
	
	virtual float get_anim_time() = 0;
	virtual int get_anim_condition() = 0;
	
	virtual Vect2 get_direction() = 0;
	};
}