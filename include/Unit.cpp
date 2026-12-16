#include "Unit.h"
#include "Entity_manager.h"
#include "Navigation_manager.h"
//debug only
// SERIOUSLY REMEMBER TO DELETE THAT!!!
#include <iostream>

using namespace rmn;

Unit::Unit()
{
	current_orders = Order(Order::ORDER_TYPE::HALT, Vect2::zeros(), weak_ptr<Entity>());
	time_to_scan = 0;
}

Unit::~Unit()
{
	
}

bool Unit::recieve_damage(int damage)
{
	std::cout << "unit " + name + " is recieving damage";
	hp -= damage;
	std::cout << " remaining hp = " << hp << '\n';
	if(hp <= 0)
	{
		std::cout << "I DIED! " + name << '\n';
		is_allready_dead = true;
		death();
		//delete this;
		return true;
	}
	else if(hp > max_hp)
	{
		hp = max_hp;
		return false;
	}
	return false;
}

void Unit::death()
{
	Entity_manager::Instance()->Increment_entities_to_kill();
	//Entity_manager::Instance()->Destroy_entity(this);
}

Vect2 Unit::get_position() const
{
	return position;
}

void Unit::set_position(Vect2 new_position)
{
	position = new_position;
}

void Unit::set_max_hp(int _max_hp)
{
	if(_max_hp < 0)
		return;
	max_hp = _max_hp;
	hp = _max_hp;
}

void Unit::set_hp(int _hp)
{
	if(_hp > max_hp || _hp < 0)
		return;
	hp = _hp;
}

Unit* Unit::Clone() const
{
	Unit* n_unit = new Unit(*this);
	n_unit->assignWeapon(*weapon);
	return n_unit;
}

int Unit::my_type()
{
	return 1;
}

void Unit::new_orders(Order* order)// trzeba wymienic na Order order
{
	if(order->type == current_orders.type && order->position == current_orders.position 
		&& order->target.lock() == current_orders.target.lock())
	{
		std::cout << name << " same orders recieved\n";
		return;
	}
	std::cout << name << " has recieved new orders ";
	current_orders = *order;
	std::cout << "order type: " << current_orders.type << ' ';
	if(current_orders.type == Order::ORDER_TYPE::MOVE || current_orders.type == Order::ORDER_TYPE::A_MOVE)
	{
		current_orders.position.x = (int)(current_orders.position.x + 0.5f);
		current_orders.position.y = (int)(current_orders.position.y + 0.5f);
		if(current_orders.type == Order::ORDER_TYPE::A_MOVE)
		{
			if(!commencing_assault)
			{
				commencing_assault = true;
				assault_pos = current_orders.position;
			}
		}
		current_target_index = 0;
		current_path.clear();
		current_path = aquire_path(position, current_orders.position);
		if(current_path.empty())
		{
			std::cout << "no way to reach";
		}
		for(Vect2 vect : current_path)
		{
			std::cout << vect.x << '-' << vect.y << "   ";
		}
		std::cout << '\n';
	}
	else if(current_orders.type == Order::ORDER_TYPE::ATTACK)
	{
		std::cout << "someone will die this day\n";
		current_path.clear();
	}
	else if(current_orders.type == Order::ORDER_TYPE::HALT)
	{
		commencing_assault = false;
	}
}

void Unit::update(float delta_time)
{
	if(is_allready_dead)
	{
		return;
	}
	
	time_to_scan -= delta_time;
	anim_time += delta_time*10;
	/*if(anim_cond != 0)
	{
		anim_time += delta_time*10;
	}
	else
	{
		anim_time = 0;
	}*/
	//std::cout << "unit " << name << " is updating\n";
	switch((int)current_orders.type)
	{
	case Order::ORDER_TYPE::MOVE:
	{
		if(!current_orders.target.expired())
		{
			auto tgt = current_orders.target.lock();
			if(!tgt->get_is_dead())
			{
				if(weapon->is_target_in_range(position, tgt))
				{
					//std::cout << "ENEMY IN RANGE\n";
					if(fire_weapon(position, tgt))
					{
						std::cout << "Target neutralized!\n";
						if(commencing_assault)
						{
							Order orders = Order(Order::ORDER_TYPE::A_MOVE, assault_pos, std::weak_ptr<Entity>());
							new_orders(&orders);
						}
						else
						{
							current_orders.type = Order::ORDER_TYPE::HALT;
							break;
						}
					}
					else//moze obciazac procek
					{// da sie zoptymalizowac -> if sciezka i tak konczy sie blisko celu, uzyj starej sciezki
						Order orders = Order(Order::ORDER_TYPE::ATTACK, Vect2::zeros(), std::weak_ptr<Entity>());
						new_orders(&orders);
						break;
					}
				}
			}
		}
		anim_cond = 1;
		if(!MoveAlongPath(current_path, speed*delta_time))
		{
			std::cout << "WE HAVE ARRIVED!\n";
			current_orders.type = Order::ORDER_TYPE::HALT;
		}
		break;
	}
	case Order::ORDER_TYPE::ATTACK:
	{
		anim_cond = 0;
		if(current_orders.target.expired())
		{
			if(commencing_assault)
			{
				Order orders = Order(Order::ORDER_TYPE::A_MOVE, assault_pos, std::weak_ptr<Entity>());
				new_orders(&orders);
			}
			else
			{
				current_orders.type = Order::ORDER_TYPE::HALT;
			}
			break;
		}
		auto tgt = current_orders.target.lock();
		
		if(tgt->get_is_dead())
		{
			std::cout << "He is allready dead\n";
			if(commencing_assault)
			{
				Order orders = Order(Order::ORDER_TYPE::A_MOVE, assault_pos, std::weak_ptr<Entity>());
				new_orders(&orders);
			}
			else
			{
				current_orders.type = Order::ORDER_TYPE::HALT;
			}
		}
		else if(weapon->is_target_in_range(position, tgt))
		{
			//std::cout << "ENEMY IN RANGE\n";
			if(fire_weapon(position, tgt))
			{
				std::cout << "Target neutralized!\n";
				if(commencing_assault)
				{
					Order orders = Order(Order::ORDER_TYPE::A_MOVE, assault_pos, std::weak_ptr<Entity>());
					new_orders(&orders);
				}
				else
				{
					current_orders.type = Order::ORDER_TYPE::HALT;
				}
			}
		}
		else
		{
			Order orders = Order(Order::ORDER_TYPE::MOVE, tgt->get_position(), current_orders.target);
			new_orders(&orders);
		}
		break;
	}
	case Order::ORDER_TYPE::A_MOVE:
	{
		anim_cond = 1;
		if(!MoveAlongPath(current_path, speed*delta_time))
		{
			std::cout << "A_MOVE - WE HAVE ARRIVED!\n";
			commencing_assault = false;
			current_orders.type = Order::ORDER_TYPE::HALT;
		}
		weak_ptr<Entity> threat;
		if(scan_if_time(threat,weapon->get_range_sqr()))
		{
			Order orders = Order(Order::ORDER_TYPE::ATTACK, Vect2::zeros(), threat);
			new_orders(&orders);
		}
		break;
	}
	case Order::ORDER_TYPE::HALT:
	{
		anim_cond = 0;
		weak_ptr<Entity> threat;
		if(scan_if_time(threat, weapon->get_range_sqr()))
		{
			Order orders = Order(Order::ORDER_TYPE::ATTACK, Vect2::zeros(), threat);
			new_orders(&orders);
		}
		break;
	}
	}
}

void Unit::set_speed(float _speed)
{
	speed = _speed;
}

bool Unit::MoveAlongPath(const std::vector<Vect2>& path, float delta)//need to take look at this, unit selects last point
{
	if (path.empty())
	{
		return false; // *insert megamind meme* No path?
	}

	while (delta > 0 && current_target_index < path.size())
	{
		Vect2 cur_target = path[current_target_index];
		direction = cur_target - position;
		float distance_to_target = direction.magnitude();

		if (distance_to_target <= delta)
		{
				position = cur_target;
				delta -= distance_to_target;
				++current_target_index;
		}
		else
		{
				direction = direction.normalized();
				position = position + direction * delta;
				delta = 0;
		}
	}

	return current_target_index < path.size();
}


void Unit::assignWeapon(Weapon& _weapon)
{
	weapon = unique_ptr<Weapon>(_weapon.Clone());
	weapon->assign_owner(this);
}

bool Unit::scan_if_time(std::weak_ptr<Entity> &threat, float range)
{
	if(time_to_scan > 0)
	{
		return false;
	}
	if(owner_id == 0)
	{
		//cout << position.x << time_to_scan;
	}
	time_to_scan = randMToN(0.1f, 0.25f);
	threat = Entity_manager::Instance()->Get_closest_enemy_entity(position, range, owner_id);
	//if(name == "rifleman")
	//	cout << threat.expired() << "threat detected\n";
	return !threat.expired();
}

std::vector<Vect2> Unit::aquire_path(Vect2 pos_from, Vect2 pos_to)
{
	return Navigation_manager::Instance()->get_path(pos_from, pos_to);
}

bool Unit::fire_weapon(rmn::Vect2 pos, std::weak_ptr<Entity> tgt)
{
	return weapon->fire_at_target(pos, tgt);
}