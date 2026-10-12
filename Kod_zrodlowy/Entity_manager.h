#pragma once
#include <vector>
#include <chrono>
#include <memory>
#include <map>

#include "Entity.h"
#include "Order.h"
#include "Vect2.h"
#include "raylib.h"
namespace rmn
{	
/// \brief tworzy, usowa i aktualizuje jednostki
class Entity_manager
{
	static Entity_manager* ms_instance;

private:
	Entity_manager(const Entity_manager&) = delete;
	Entity_manager& operator=(const Entity_manager&) = delete;
	Entity_manager(Entity_manager&&) = delete;
	Entity_manager& operator=(Entity_manager&&) = delete;
	
	std::vector<std::shared_ptr<Entity>> alive_entities; ///< wszystkie entity zdolne do akcji
	//std::vector<std::unique_ptr<Entity>> alive_entities;
	std::vector<std::weak_ptr<Entity>> selected_entities; ///< entity ktore moga otrzymac rozkazy
	int entities_to_kill;
	
	std::map<int, std::vector<std::string>> lost_primaries; ///< ktore stracone technologie trzeba rozpatrzyc
	bool tech_lost_this_update = false; ///< czy sa stracone technologie do rozpatrzenia
	
	float spawn_timer = 7.0f;
	int wave_ix = 0;
	
	int difficulty;
public:
	static Entity_manager* Instance();
	static void Release();
	
	//affecting entities
	///\brief wywolaj Entity::update dla kazdego Entity w alive_entities i rozpatrz martwe jednostki
	void Update();
	bool Damage_entity(int entity_ix, int damage);
	
	///\brief uszkadza entities bedace w alive_entities o wartosc damage w zasiegu r od pos
	void Damage_entities_in_area(Vect2 pos, int damage, float range = 1.0f);
	
	///\brief uszkadza entities bedace w alive_entities o wartosc damage w zasiegu r od pos, majace przynaleznosc do gracza owner
	void Damage_allied_in_area(Vect2 pos, int damage, float range, int owner);
	
	///\brief stara metoda, nie uzywac
	bool Destroy_entity(Entity* entity_ptr);// delete later
	
	///\brief zasygnalizuj ze do rozpatrzenia beda martwe jednostki
	void Increment_entities_to_kill();
	
	///\brief tworzy nowa Entity i dodaje ja do alive_entities
	///\param spawned_entity_ptr Referencja do Entity ktorej kopia zostanie utworzona
	///\param _pos gdzie umiescic kopie
	///\param _owner_id przynaleznosc
	void Spawn_entity(Entity& spawned_entity_ptr, Vect2 _pos, int _owner_id = 1);
	
	///\brief kazda jednostka z selected_entities otrzyma rozkaz passed_order
	bool pass_orders(Order passed_order);
	
	//selecting entities
	
	///\brief skasuje wektor selected_entities i zastapi go wektorem 1 elementowym
	bool Select_entities(Vect2 pos, int _owner_id = 1, float range = 1.0f);
	///\brief skasuje wektor selected_entities i zastapi go wektorem jednostek pomiedzy pos_a i pos_b
	bool Select_entities(Vect2 pos_a, Vect2 pos_b, int _owner_id = 1);
	bool Select_entities(int ix);//debug only
	void Deselect_all();
	
	///\brief sygnalizuje ze technologia zostala stracona
	///\param tech_owner kto stracil technologie
	///\param tech_name jaka technologia zostala stracona
	void Signal_primary_tech_lost(int tech_owner, std::string tech_name);
	
	///\brief jesli w tym Update wywolano Signal_primary_tech_lost, sprawdzi, czy gracze maja technologie zdolna zastapic stracona
	void Reselect_primary_tech();
	
	//returning entities close to
	std::weak_ptr<rmn::Entity> Get_closest_entity(Vect2 pos, float range = 1.0f) const;
	std::weak_ptr<rmn::Entity> Get_closest_entity_of_type(Vect2 pos, float range = 1.0f, int ent_type = 1) const;
	std::weak_ptr<rmn::Entity> Get_closest_allied_entity_of_type(Vect2 pos, float range = 1.0f, int owner = 0, int ent_type = 1) const;
	std::weak_ptr<rmn::Entity> Get_closest_enemy_entity(Vect2 pos, float range = 1.0f, int owner = 0) const;
	
	//DEBUG PURPOSES ONLY!
	std::string display_all_alive_entities();
	std::string display_selected_entities();
	
	float delta_time();
	///\brief stara funkcja - nie uzywac
	void draw_entities(Texture2D texture, int side);
	///\brief stara funkcja - nie uzywac
	void draw_entities(Texture2D texture_tanks, Texture2D texture_buildings, int side);
	///\brief stara funkcja - nie uzywac
	void draw_entities(Texture2D texture_tanks, Texture2D texture_buildings, Texture2D texture_buildingsB, Texture2D texture_buildingsC, int side);
	
	///\brief tymczasowe rozwiazanie, do usuniecia w przyszlasci
	///tworzy fale wrogow i karze im atakowac baze gracza
	void Spawn_wave_and_attack(int ix);
	
	void set_difficulty(int diff)
	{
		difficulty = diff;
	}
private:
	Entity_manager();
	~Entity_manager();
	
	std::chrono::steady_clock::time_point last_time;
};

}

