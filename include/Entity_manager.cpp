#include "Entity_manager.h"
#include "raylib.h"
#include <algorithm>
#include <stdexcept>
#include <queue>
#include <cmath>
#include "Navigation_manager.h"
#include "Game_manager.h"
#include "Renderer.h"

#include <iostream>

rmn::Entity_manager* rmn::Entity_manager::ms_instance{ nullptr };

rmn::Entity_manager::Entity_manager()
{
	last_time = std::chrono::steady_clock::now();
	entities_to_kill = 0;
}

rmn::Entity_manager::~Entity_manager()
{
	/*for(rmn::Entity* ent : alive_entities)
	{
		delete ent;
	}*/
}

rmn::Entity_manager* rmn::Entity_manager::Instance()
{
	if (ms_instance == nullptr) { //nullptr
		ms_instance = new rmn::Entity_manager{};
	}
	return ms_instance;
}

void rmn::Entity_manager::Release()
{
	delete ms_instance;
	ms_instance = nullptr; //nullptr;
}

void rmn::Entity_manager::Update()
{
	float dt = delta_time();
	
	for(auto& ent : alive_entities)
	{
		ent->update(dt);
	}
	
	spawn_timer += dt;
	if(spawn_timer > 35.0f)
	{
		spawn_timer -= 20.0f;
		Spawn_wave_and_attack((int)(wave_ix/difficulty));
		wave_ix++;
	}
	
	if(entities_to_kill > 0)
	{
		for(int i = alive_entities.size()-1; i >= 0; i--)
		{
			if(alive_entities[i]->get_is_dead())
			{
				alive_entities.erase(alive_entities.begin() + i);
				entities_to_kill--;
			}
			if(entities_to_kill == 0)
			{
				break;
			}
		}
	}
	if(entities_to_kill != 0)
	{
		throw std::runtime_error("Error, some entities have failed to die\n");
	}
	if(tech_lost_this_update)
	{
		Reselect_primary_tech();
	}
}

void rmn::Entity_manager::Spawn_entity(rmn::Entity& spawned_entity_ptr, Vect2 _pos, int _owner_id)
{
	std::shared_ptr<rmn::Entity> _entity = (std::shared_ptr<rmn::Entity>)spawned_entity_ptr.Clone();
	alive_entities.push_back(_entity);
	_entity->owner_id = _owner_id;
	_entity->set_position(_pos);
	
	if(_entity->my_type() == 2)//building
	{
		if(!Game_manager::Instance()->get_any_player_technology(_entity->name, _owner_id))
		{
			std::weak_ptr<Entity> tech = _entity;
			Game_manager::Instance()->set_any_player_technology(tech, _owner_id);
		}
	}

	Renderer::Instance()->AddNewEntityToDrawList(_entity);
}

std::string rmn::Entity_manager::display_all_alive_entities()
{
	std::string _str = "";
	int ix = 0;
	for(const auto& i : alive_entities)
	{
		_str += i->name;
		_str += " ix = ";
		_str += ('0' + ix);
		_str += "\t\t" + std::to_string(i->get_position().x) + " " + std::to_string(i->get_position().y);
		_str += '\n';
		ix++;
	}
	return _str;
}

std::string rmn::Entity_manager::display_selected_entities()
{
	std::string _str = "";
	int ix = 0;
	for (const auto& ent : selected_entities)
	{
		if(ent.expired())
		{
			std::cout << "selected entity deleted!\n";
			continue;
		}
		auto ptr = ent.lock();
		_str += ptr->name;
		_str += " ix = ";
		_str += std::to_string(ix);
		_str += '\n';
		ix++;
	}
	return _str;
}

bool rmn::Entity_manager::Damage_entity(int entity_ix, int damage)
{
	if(entity_ix >= 0 && (long unsigned int)entity_ix < alive_entities.size())
	{
		alive_entities.at(entity_ix)->recieve_damage(damage);
		return true;
	}
	return false;
}


bool rmn::Entity_manager::Destroy_entity(Entity* entity_ptr)
{
	/*std::vector<Entity*>::iterator it;
	it = std::find(alive_entities.begin(), alive_entities.end(), entity_ptr);
	if(it != alive_entities.end())
	{
		//int ix = std::distance(alive_entities.begin(), it);
		//std::distance(alive_entities.begin(), it);
		//delete alive_entities[ix];
		std::cout << *it << ' ' << (*it)->name << " dispray iterator\n";
		//delete (*it);
		//(*it) = nullptr;
		std::cout << *it << " dispray iterator\n";
		alive_entities.erase(it);
		return true;
	}
	return false;*/
	return false;
}

void rmn::Entity_manager::Increment_entities_to_kill()
{
	entities_to_kill++;
}

bool rmn::Entity_manager::Select_entities(Vect2 pos, int _owner_id, float range) //default rng in .h
{
	std::weak_ptr<Entity> closest_entity;
	selected_entities.clear();
	float min_dist_squared = range * range;
	for (auto& ent : alive_entities)
	{
		ent->set_is_selected(false, true);
		if (ent->owner_id == _owner_id) {
			float dist_squared = (ent->get_position().x - pos.x) * (ent->get_position().x - pos.x) +
								 (ent->get_position().y - pos.y) * (ent->get_position().y - pos.y);
			if (dist_squared <= min_dist_squared) {
				closest_entity = ent;
				min_dist_squared = dist_squared;
			}
		}
	}
	if(!closest_entity.expired())
	{
		closest_entity.lock()->set_is_selected(true, true);
		selected_entities = {closest_entity};
		return true;
	}
	return false;
}

void rmn::Entity_manager::Damage_entities_in_area(Vect2 pos, int damage, float range)
{
	float range_squared = range * range;
	for (auto& ent : alive_entities)
	{
		float dist_squared = (ent->get_position().x - pos.x) * (ent->get_position().x - pos.x) +
							 (ent->get_position().y - pos.y) * (ent->get_position().y - pos.y);
		if (dist_squared <= range_squared) {
			ent->recieve_damage(damage);
		}
	}
}

void rmn::Entity_manager::Damage_allied_in_area(Vect2 pos, int damage, float range, int owner)
{
	float range_squared = range * range;
	for (auto& ent : alive_entities)
	{
		float dist_squared = (ent->get_position().x - pos.x) * (ent->get_position().x - pos.x) +
							 (ent->get_position().y - pos.y) * (ent->get_position().y - pos.y);
		if (dist_squared <= range_squared && ent->owner_id == owner) {
			ent->recieve_damage(damage);
		}
	}
}

bool rmn::Entity_manager::Select_entities(Vect2 pos_a, Vect2 pos_b, int _owner_id)
{
	selected_entities.clear();
	float min_x = std::min(pos_a.x, pos_b.x);
	float max_x = std::max(pos_a.x, pos_b.x);
	float min_y = std::min(pos_a.y, pos_b.y);
	float max_y = std::max(pos_a.y, pos_b.y);
	
	for (auto& ent : alive_entities) {
		ent->set_is_selected(false);
		if (ent->owner_id == _owner_id) {
			//std::cout << "POSITION" << ent->get_position().x;
			if (ent->get_position().x >= min_x && ent->get_position().x <= max_x &&
				ent->get_position().y >= min_y && ent->get_position().y <= max_y)
			{
				//cout << ent->name << ' ' << "selected\n";
				ent->set_is_selected(true);
				//cout << ent->get_is_selected() << '\n';
				selected_entities.push_back(ent);
			}
		}
	}
	return !selected_entities.empty();
}

bool rmn::Entity_manager::Select_entities(int ix)
{
	return false;
}

void rmn::Entity_manager::Deselect_all()
{
	selected_entities.clear();
}

bool rmn::Entity_manager::pass_orders(Order passed_order)
{
	std::cout << "passing orders " << passed_order.position.x << '-' << passed_order.position.y << '\n';
	bool is_move_order = false;
	queue<Vect2> formation_queue;
	if(passed_order.type == Order::ORDER_TYPE::MOVE || passed_order.type == Order::ORDER_TYPE::A_MOVE)
	{
		is_move_order = true;
		formation_queue = Navigation_manager::Instance()->get_closest_positions(passed_order.position, selected_entities.size());
	}
	for(auto& ent : selected_entities)
	{
		if(ent.expired())
		{
			continue;
		}
		if(is_move_order)
		{
			passed_order.position = formation_queue.front();
			formation_queue.pop();
		}
		auto ptr = ent.lock();//makes things shared
		ptr->new_orders(&passed_order);
	}
	return !selected_entities.empty(); 
}

float rmn::Entity_manager::delta_time()
{
	auto current_time = std::chrono::steady_clock::now();
	std::chrono::duration<float, std::milli> delta = current_time - last_time;
	last_time = current_time;
	return delta.count()/1000;
}

void rmn::Entity_manager::draw_entities(Texture2D texture, int side)
{
	//std::cout << "draw loop" << alive_entities.size() << '\n';
	for(auto& ent : alive_entities)
	{
		Vect2 vect = ent->get_position();
		//std::cout << "unit pos" << vect.x << ' ' << vect.y << '\n';
		vect *= 100;
		//DrawTexture(texture, (int)(vect.x+0.5f)*side, (int)(vect.y+0.5f)*side, RAYWHITE);
		DrawTexture(texture, (vect.x+0.5f)*side, (vect.y+0.5f)*side, RAYWHITE);
	}
}

void rmn::Entity_manager::draw_entities(Texture2D texture_tanks, Texture2D texture_buildings, int side)
{
	for(const auto& ent : alive_entities)
	{
		Vect2 vect = ent->get_position();
		//std::cout << "unit pos" << vect.x << ' ' << vect.y << '\n';
		if(ent->my_type() == 1)
		{
			//DrawTexture(texture_tanks, (int)(vect.x+0.5f)*side, (int)(vect.y+0.5f)*side, RAYWHITE);
			//DrawTexture(texture_tanks, (float)(vect.x)*side, (float)(vect.y)*side, WHITE);
			DrawTexturePro(texture_tanks, {0.0f, 0.0f, (float)texture_tanks.width, (float)texture_tanks.height},
				{(float)(vect.x)*side, (float)(vect.y)*side, 16.0f, 16.0f},
				(Vector2){0, 0}, 0, WHITE);
		}
		else
		{
			//DrawTexture(texture_buildings, (int)(vect.x+0.5f)*side, (int)(vect.y+0.5f)*side, RAYWHITE);
			//DrawTexture(texture_buildings, (float)(vect.x)*side, (float)(vect.y)*side, RAYWHITE);
			DrawTexturePro(texture_buildings, {0.0f, 0.0f, (float)texture_buildings.width, (float)texture_buildings.height},
				{(float)(vect.x)*side, (float)(vect.y)*side, 32.0f, 32.0f},
				(Vector2){0, 0}, 0, WHITE);
		}
	}
}

void rmn::Entity_manager::draw_entities(Texture2D texture_tanks, Texture2D texture_buildings, Texture2D texture_buildingsB, Texture2D texture_buildingsC, int side)
{
	for(const auto& ent : alive_entities)
	{
		Vect2 vect = ent->get_position();
		//std::cout << "unit pos" << vect.x << ' ' << vect.y << '\n';
		if(ent->my_type() == 1)
		{
			//DrawTexture(texture_tanks, (int)(vect.x+0.5f)*side, (int)(vect.y+0.5f)*side, RAYWHITE);
			//DrawTexture(texture_tanks, (float)(vect.x)*side, (float)(vect.y)*side, WHITE);
			DrawTexturePro(texture_tanks, {0.0f, 0.0f, (float)texture_tanks.width, (float)texture_tanks.height},
				{(float)(vect.x)*side, (float)(vect.y)*side, 16.0f, 16.0f},
				(Vector2){0, 0}, 0, WHITE);
		}
		else
		{
			//DrawTexture(texture_buildings, (int)(vect.x+0.5f)*side, (int)(vect.y+0.5f)*side, RAYWHITE);
			//DrawTexture(texture_buildings, (float)(vect.x)*side, (float)(vect.y)*side, RAYWHITE);
			if(ent->name == "buildingA")
			{
				DrawTexturePro(texture_buildings, {0.0f, 0.0f, (float)texture_buildings.width, (float)texture_buildings.height},
				{(float)(vect.x)*side, (float)(vect.y)*side, 32.0f, 32.0f},
				(Vector2){0, 0}, 0, WHITE);
			}
			else if(ent->name == "buildingB")
			{
				DrawTexturePro(texture_buildingsB, {0.0f, 0.0f, (float)texture_buildings.width, (float)texture_buildings.height},
				{(float)(vect.x)*side, (float)(vect.y)*side, 32.0f, 32.0f},
				(Vector2){0, 0}, 0, WHITE);
			}
			else if(ent->name == "buildingC")
			{
				DrawTexturePro(texture_buildingsC, {0.0f, 0.0f, (float)texture_buildings.width, (float)texture_buildings.height},
				{(float)(vect.x)*side, (float)(vect.y)*side, 32.0f, 32.0f},
				(Vector2){0, 0}, 0, WHITE);
			}
		}
	}
}

std::weak_ptr<rmn::Entity> rmn::Entity_manager::Get_closest_entity(Vect2 pos, float range) const
{
	std::weak_ptr<Entity> closest_entity;
	float min_dist_squared = range * range;
	for (auto& ent : alive_entities)
	{
		float dist_squared = (ent->get_position().x - pos.x) * (ent->get_position().x - pos.x) +
							 (ent->get_position().y - pos.y) * (ent->get_position().y - pos.y);
		if (dist_squared <= min_dist_squared)
		{
			closest_entity = ent;
			min_dist_squared = dist_squared;
		}
	}
	return closest_entity;
}

std::weak_ptr<rmn::Entity> rmn::Entity_manager::Get_closest_entity_of_type(Vect2 pos, float range, int ent_type) const
{
	std::weak_ptr<Entity> closest_entity;
	float min_dist_squared = range * range;
	for (auto& ent : alive_entities)
	{
		float dist_squared = (ent->get_position().x - pos.x) * (ent->get_position().x - pos.x) +
							 (ent->get_position().y - pos.y) * (ent->get_position().y - pos.y);
		if (dist_squared <= min_dist_squared && ent->my_type() == ent_type)
		{
			closest_entity = ent;
			min_dist_squared = dist_squared;
		}
	}
	return closest_entity;
}

std::weak_ptr<rmn::Entity> rmn::Entity_manager::Get_closest_allied_entity_of_type(Vect2 pos, float range, int owner, int ent_type) const
{
	std::weak_ptr<Entity> closest_entity;
	float min_dist_squared = range * range;
	for (auto& ent : alive_entities)
	{
		float dist_squared = (ent->get_position().x - pos.x) * (ent->get_position().x - pos.x) +
							 (ent->get_position().y - pos.y) * (ent->get_position().y - pos.y);
		if (dist_squared <= min_dist_squared && ent->owner_id == owner && ent->my_type() == ent_type)
		{
			closest_entity = ent;
			min_dist_squared = dist_squared;
		}
	}
	return closest_entity;
}

std::weak_ptr<rmn::Entity> rmn::Entity_manager::Get_closest_enemy_entity(Vect2 pos, float range_sqr, int owner) const
{
	std::weak_ptr<Entity> closest_entity;
	float min_dist_squared = range_sqr;
	for (auto& ent : alive_entities)
	{
		float dist_squared = (ent->get_position().x - pos.x) * (ent->get_position().x - pos.x) +
							 (ent->get_position().y - pos.y) * (ent->get_position().y - pos.y);
		if (dist_squared <= min_dist_squared && ent->owner_id != owner)
		{
			closest_entity = ent;
			min_dist_squared = dist_squared;
		}
	}
	return closest_entity;
}

void rmn::Entity_manager::Signal_primary_tech_lost(int tech_owner, std::string tech_name)
{
	if(lost_primaries.find(tech_owner) == lost_primaries.end())
	{
		lost_primaries[tech_owner] = vector<std::string>();
	}
	lost_primaries[tech_owner].push_back(tech_name);
	tech_lost_this_update = true;
}

void rmn::Entity_manager::Reselect_primary_tech()
{
	for (auto& _owner : lost_primaries)
	{
		for (auto& tech : _owner.second)
		{
			if(tech == "constructor")
			{
				Game_manager::Instance()->get_victor();
			}
			bool replacemet_found = false;
			for (auto& ent : alive_entities)
			{
				if(ent->name == tech)
				{
					weak_ptr<Entity> ptr;
					ptr = ent;
					Game_manager::Instance()->set_any_player_technology(ptr, ent->owner_id);
					replacemet_found = true;
					break;
				}
			}
			if(replacemet_found)
			{
				cout << "primary building " << tech << " reselected\n";
			}
			else
			{
				cout << "building " << tech << " could not be replaced\n";
			}
		}
		_owner.second.clear();
	}
	tech_lost_this_update = false;
}


void rmn::Entity_manager::Spawn_wave_and_attack(int ix) //5 3
{
	map<std::string, int> mp;
	Vect2 v2 = Vect2(25, 18);
	queue<Vect2> start_positions = Navigation_manager::Instance()->get_closest_positions(v2, 15);
	SCT_manager::Instance()->get_wave(mp, ix);
	Order ord = Order(Order::ORDER_TYPE::A_MOVE, Vect2(5, 4), weak_ptr<Entity>());
	for(auto &w : mp)
	{
		std::string name = w.first;
		int nr = w.second;
		for(int i = 0; i < nr; i++)
		{
			v2 = start_positions.front();
			if(!start_positions.empty())
			{
				start_positions.pop();
			}
			Entity* ent_to_spawn;
			SCT_manager::Instance()->get_that_entity(name, ent_to_spawn);
			Spawn_entity(*ent_to_spawn, v2, 1);
			alive_entities[alive_entities.size()-1]->new_orders(&ord);
		}
	}
}