#pragma once
#include <string>
#include <algorithm>
#include <memory>
#include <vector>
#include "Entity.h"
#include "Unit.h"
#include "Building.h"
#include "Weapon.h"
#include "Beam.h"


namespace rmn
{

///\brief zawiera wzorce Weapon , Entity i Beam
class SCT_manager
{
	static SCT_manager* ms_instance;

private:
	SCT_manager(const SCT_manager&) = delete;
	SCT_manager& operator=(const SCT_manager&) = delete;
	SCT_manager(SCT_manager&&) = delete;
	SCT_manager& operator=(SCT_manager&&) = delete;
	
	std::vector<std::shared_ptr<Entity>> entity_templates;
	std::vector<std::shared_ptr<Weapon>> weapon_templates;
	std::vector<Beam*> beam_templates;// <- really needs to be improved, begging for a mem leak
	
	std::vector<std::map<std::string, int>> waves;
public:
	static SCT_manager* Instance();
	static void Release();
	
	bool get_that_entity(std::string _name, Entity* &result_return_reference);
	bool get_that_weapon(std::string _name, Weapon &result_return_reference);
	std::string get_unit_names();
	
	///\brieg tworzy template broni
	void forge_weapon_SCT(std::string _weapon_name, float _damage, float _range, float _rtime, int _beam_variant);//beam variant temporary
	///\brieg tworzy template jednostki
	void forge_unit_SCT(std::string _unit_name, int _max_hp, std::string _anim_name, std::string _weapon_wielded, float _speed, std::string _tech_req, int _price_per);
	///\brieg tworzy template budynku
	void forge_building_SCT(std::string _building_name, int _max_hp, std::string _anim_name, std::string _tech_req, int _price_per);
	
	///\brieg tworzy template budynku produkujacego zasoby
	void forge_rsrce_mkr_SCT(std::string _building_name, int _max_hp, std::string _anim_name, std::string _tech_req, int _price_per);
	///\brieg tworzy template jednostki naprawczej
	void forge_sply_unit_SCT(std::string _unit_name, int _max_hp, std::string _anim_name, std::string _weapon_wielded, float _speed, std::string _tech_req, int _price_per);
	///\brieg tworzy template jednostki latajacej
	void forge_fly_unit_SCT(std::string _unit_name, int _max_hp, std::string _anim_name, std::string _weapon_wielded, float _speed, std::string _tech_req, int _price_per);
	///\brieg tworzy template jednostki rozstawianej
	void forge_deployable_SCT(std::string _unit_name, int _max_hp, std::string _anim_name, std::string _weapon_wielded, float _speed, std::string _tech_req, int _price_per);
	
	void get_wave(std::map<std::string, int> &mp, int waveix);
private:
	SCT_manager();
	~SCT_manager();

};

}

