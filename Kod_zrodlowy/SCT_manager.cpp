#include "SCT_manager.h"
#include "Resource_maker.h"
#include "Supply_unit.h"
#include "Deployable_unit.h"
#include "Flying_unit.h"

rmn::SCT_manager* rmn::SCT_manager::ms_instance{ nullptr };

rmn::SCT_manager::SCT_manager()
{
	//Unit* test_unit;
	std::string newname;
	//beams
	{//0 - Red beam (cannon), 1 - Green beam (autocannon), 2 - Blue beam (field gun), 3 - Gold beam (machinegun)
		Beam* Red_beam;
		Red_beam = new rmn::Beam(RED, 1.2f);
		Beam* Green_beam;
		Green_beam = new rmn::Beam(GREEN, 0.5f);
		Beam* Blue_beam;
		Blue_beam = new rmn::Beam(BLUE, 1.4f);
		Beam* Gold_beam;
		Gold_beam = new rmn::Beam(GOLD, 0.3f);
		
		beam_templates.push_back(Red_beam);
		beam_templates.push_back(Green_beam);
		beam_templates.push_back(Blue_beam);
		beam_templates.push_back(Gold_beam);
	}
	//weapon
	{
		Beam* test_beam;
		test_beam = new rmn::Beam(GREEN, 0.5f);
		
		auto test_weapon = std::make_shared<Weapon>("test_weapon", 25.0f, 5.0f, 5.0f, test_beam);
		weapon_templates.push_back(test_weapon);
	}
	//armed unit
	{
		auto test_unit = std::make_shared<Unit>();
		newname = "test1";
		test_unit->name = newname;
		test_unit->set_max_hp(100);
		test_unit->set_speed(2.0f);
		test_unit->assignWeapon(*weapon_templates[0]);
		entity_templates.push_back(test_unit);
	}
	//waves
	{
		std::map<std::string, int> wave1, wave2, wave3, wave4, wave5, wave6;
		wave1["ranger"] = 1;
		wave1["rifleman"] = 2;
		wave2["ranger"] = 1;
		wave2["rifleman"] = 5;
		wave3["ranger"] = 2;
		wave3["rifleman"] = 2;
		wave3["light_tank"] = 1;
		wave4["flame_trooper"] = 1;
		wave4["rifleman"] = 2;
		wave4["light_tank"] = 2;
		wave5["ranger"] = 2;
		wave5["mech"] = 2;
		wave5["light_tank"] = 2;
		wave6["exoskeleton"] = 1;
		wave6["ranger"] = 2;
		wave6["mech"] = 2;
		wave6["light_tank"] = 2;
		wave6["heavy_tank"] = 1;
		waves.push_back(wave1);
		waves.push_back(wave2);
		waves.push_back(wave3);
		waves.push_back(wave4);
		waves.push_back(wave5);
		waves.push_back(wave6);
	}
	//test units
	/*for(int i = 0; i < 5; i++)
	{
		test_unit = new Unit;
		newname = "test";
		newname += (char)('2' + i);
		test_unit->name = newname;
		test_unit->set_max_hp(50*(i+1));
		test_unit->set_speed((((float)i + 1)*0.5f));
		entity_templates.push_back(test_unit);
	}*/
	//building
	{
		auto test_building = std::make_shared<Building>();
		newname = "test_building";
		test_building->name = newname;
		test_building->set_max_hp(100);
		//entity_templates.push_back(test_building); DISABLED FOR TESTING
	}
	/*{
		auto test_building = std::make_shared<Building>();
		newname = "buildingA";
		test_building->name = newname;
		test_building->set_max_hp(100);
		entity_templates.push_back(test_building);
		
		test_building = std::make_shared<Building>();
		test_building->name = "buildingB";
		test_building->set_max_hp(75);
		entity_templates.push_back(test_building);
		
		test_building = std::make_shared<Building>();
		test_building->name = "buildingC";
		test_building->set_max_hp(25);
		entity_templates.push_back(test_building);
	}*/
}

void rmn::SCT_manager::get_wave(std::map<std::string, int> &mp, int waveix)//TEMPORARY
{
	if(waveix >= waves.size())
	{
		waveix = waves.size()-1;
	}
	mp = waves[waveix];
}

rmn::SCT_manager::~SCT_manager()
{
	for(Beam* beam : beam_templates)
	{
		delete beam;
	}
}

rmn::SCT_manager* rmn::SCT_manager::Instance()
{
	if (ms_instance == nullptr) {
		ms_instance = new rmn::SCT_manager{};
	}
	return ms_instance;
}


void rmn::SCT_manager::Release()
{
	delete ms_instance;
	ms_instance = nullptr;
}

bool rmn::SCT_manager::get_that_entity(std::string _name, Entity* &result_return_reference)
{
	for(auto& ent : entity_templates)
	{
		if(ent->name == _name)
		{
			result_return_reference = ent.get();
			return true;
		}
	}
	return false;//no such entiry
}

bool rmn::SCT_manager::get_that_weapon(std::string _name, Weapon &result_return_reference)
{
	for(auto& wpn : weapon_templates)
	{
		if(wpn->name == _name)
		{
			result_return_reference = *wpn.get();
			return true;
		}
	}
	return false;//no such weapon
}

std::string rmn::SCT_manager::get_unit_names()
{
	std::string _str = "";
	for(auto& i : entity_templates)
	{
		_str += i->name;
		_str += '\n';
	}
	return _str;
}

void rmn::SCT_manager::forge_weapon_SCT(std::string _weapon_name, float _damage, float _range, float _rtime, int _beam_variant)
{
	auto weapon_to_forge = std::make_shared<Weapon>(_weapon_name, _damage, _range, _rtime, beam_templates[_beam_variant]);
	weapon_templates.push_back(weapon_to_forge);
}

void rmn::SCT_manager::forge_unit_SCT(std::string _unit_name, int _max_hp, std::string _anim_name, std::string _weapon_wielded, float _speed, std::string _tech_req, int _price_per)
{
	auto unit_to_forge = std::make_shared<Unit>();
	Weapon wpn;
	get_that_weapon(_weapon_wielded, wpn);
	
	unit_to_forge->name = _unit_name;
	unit_to_forge->set_max_hp(_max_hp);
	unit_to_forge->set_speed(_speed);
	unit_to_forge->assignWeapon(wpn);
	unit_to_forge->set_my_anim(_anim_name);
	unit_to_forge->set_tech_req(_tech_req);
	unit_to_forge->set_price_per(_price_per);
	entity_templates.push_back(unit_to_forge);
}

void rmn::SCT_manager::forge_building_SCT(std::string _building_name, int _max_hp, std::string _anim_name, std::string _tech_req, int _price_per)
{
	auto building_to_forge = std::make_shared<Building>();
	building_to_forge->name = _building_name;
	building_to_forge->set_max_hp(_max_hp);
	building_to_forge->set_my_anim(_anim_name);
	building_to_forge->set_tech_req(_tech_req);
	building_to_forge->set_price_per(_price_per);
	entity_templates.push_back(building_to_forge);
}

void rmn::SCT_manager::forge_rsrce_mkr_SCT(std::string _building_name, int _max_hp, std::string _anim_name, std::string _tech_req, int _price_per)
{
	std::shared_ptr<Resource_maker> building_to_forge = std::make_shared<Resource_maker>();
	building_to_forge->name = _building_name;
	building_to_forge->set_max_hp(_max_hp);
	building_to_forge->set_my_anim(_anim_name);
	building_to_forge->set_tech_req(_tech_req);
	building_to_forge->set_price_per(_price_per);
	entity_templates.push_back(building_to_forge);
}

void rmn::SCT_manager::forge_sply_unit_SCT(std::string _unit_name, int _max_hp, std::string _anim_name, std::string _weapon_wielded, float _speed, std::string _tech_req, int _price_per)
{
	auto unit_to_forge = std::make_shared<Supply_unit>();
	Weapon wpn;
	get_that_weapon(_weapon_wielded, wpn);
	
	
	unit_to_forge->name = _unit_name;
	unit_to_forge->set_max_hp(_max_hp);
	unit_to_forge->set_speed(_speed);
	unit_to_forge->assignWeapon(wpn);
	unit_to_forge->set_my_anim(_anim_name);
	unit_to_forge->set_tech_req(_tech_req);
	unit_to_forge->set_price_per(_price_per);
	entity_templates.push_back(unit_to_forge);
}

void rmn::SCT_manager::forge_fly_unit_SCT(std::string _unit_name, int _max_hp, std::string _anim_name, std::string _weapon_wielded, float _speed, std::string _tech_req, int _price_per)
{
	auto unit_to_forge = std::make_shared<Flying_unit>();
	Weapon wpn;
	get_that_weapon(_weapon_wielded, wpn);
	
	unit_to_forge->name = _unit_name;
	unit_to_forge->set_max_hp(_max_hp);
	unit_to_forge->set_speed(_speed);
	unit_to_forge->assignWeapon(wpn);
	unit_to_forge->set_my_anim(_anim_name);
	unit_to_forge->set_tech_req(_tech_req);
	unit_to_forge->set_price_per(_price_per);
	entity_templates.push_back(unit_to_forge);
}

void rmn::SCT_manager::forge_deployable_SCT(std::string _unit_name, int _max_hp, std::string _anim_name, std::string _weapon_wielded, float _speed, std::string _tech_req, int _price_per)
{
	auto unit_to_forge = std::make_shared<Deployable_unit>();
	Weapon wpn;
	get_that_weapon(_weapon_wielded, wpn);
	
	unit_to_forge->name = _unit_name;
	unit_to_forge->set_max_hp(_max_hp);
	unit_to_forge->set_speed(_speed);
	unit_to_forge->assignWeapon(wpn);
	unit_to_forge->set_my_anim(_anim_name);
	unit_to_forge->set_tech_req(_tech_req);
	unit_to_forge->set_price_per(_price_per);
	entity_templates.push_back(unit_to_forge);
}
