#include "Resource_manager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include "nlohmann/json.hpp"
#include "SCT_manager.h"

rmn::Resource_manager* rmn::Resource_manager::ms_instance{ nullptr };

rmn::Resource_manager::Resource_manager()
{
}

rmn::Resource_manager::~Resource_manager()
{
}

/*void rmn::Resource_manager::DebugDisplaySprite(int spriteIX)
{
	if(spriteIX > (int)primaryFrames.size())
	{
		spriteIX = spriteIX % primaryFrames.size();
	}
	AnimFrame frame = primaryFrames[spriteIX];
	
	DrawTexturePro(primaryAtlas, frame.source, {50, 50, 64, 64}, frame.origin, 0, WHITE);
}*/

void rmn::Resource_manager::DebugDisplayAnim(std::string animIX, int frameIX, float posX, float posY)
{
	const Animation& playedAnim = animations[animIX];
	if(frameIX >= (int)playedAnim.primaryFrames.size())
	{
		frameIX = frameIX % playedAnim.primaryFrames.size();
	}
	const AnimFrame& frame = playedAnim.primaryFrames[frameIX];
	
	DrawTexturePro(primaryAtlas, frame.source, {posX, posY, 64, 64}, frame.origin, 0, WHITE);
}

void rmn::Resource_manager::GetBothAtlases(Texture2D& _primaryAtlas, Texture2D& _secondaryAtlas)
{
	_primaryAtlas = primaryAtlas;
	_secondaryAtlas = secondaryAtlas;
}

std::unordered_map<std::string, rmn::Animation> rmn::Resource_manager::GetAnimationMap()
{
	return animations;
}

void rmn::Resource_manager::LoadAndProcessAtlas(const std::string& atlas1path, const std::string& atlas2path, const std::string& animsFilePath) 
{
	std::vector<AnimFrame> primaryFrames;
	std::vector<AnimFrame> secondaryFrames;
	
	primaryFrames = LoadAtlas(atlas1path, primaryAtlas);
	secondaryFrames = LoadAtlas(atlas2path, secondaryAtlas);

	std::vector<AnimData> animsToCreate =  parseAnimsJSONFile(animsFilePath);
	
	for(AnimData& anim : animsToCreate)
	{
		Animation newAnim;
		for(const std::string& pFrameName : anim.primaryFrameNames)
		{
			 auto it = std::find_if(primaryFrames.begin(), primaryFrames.end(), [&pFrameName](const AnimFrame& s) {
				return s.name == pFrameName;
			});
			if (it != primaryFrames.end()) {
				newAnim.primaryFrames.push_back(*it);
			} else {
				std::cout << "missing struct\n";
			}
		}
		for(const std::string& sFrameName : anim.secondaryFrameNames)
		{
			 auto it = std::find_if(secondaryFrames.begin(), secondaryFrames.end(), [&sFrameName](const AnimFrame& s) {
				return s.name == sFrameName;
			});
			if (it != secondaryFrames.end()) {
				newAnim.secondaryFrames.push_back(*it);
			} else {
				std::cout << "missing struct\n";
			}
		}
		//MORE WORK TO DO, add 2nd frames
		newAnim.drawRoutine = anim.dRoutine;
		animations[anim.name] = newAnim;
	}
}

rmn::AnimFrame rmn::Resource_manager::PackToAnimFrame(std::string nameId, int originX, int originY, int positionX, int positionY, int sourceWidth, int sourceHeight)
{
	AnimFrame frame;
	frame.name = nameId;
	//std::cout << nameId;
	Vector2 org{16.0f, 16.0f};//{(float)originX, (float)originY}; TEMP FIX
	frame.origin = org;
	Rectangle src = {(float)positionX, (float)positionY, (float)sourceWidth, (float)sourceHeight};
	frame.source = src;
	return frame;
}

std::vector<rmn::AnimFrame> rmn::Resource_manager::LoadAtlas(const std::string& filePath, Texture2D& atlasTexture)
{
	// TO BE ADDED atlasFolderPath// + "/atlas1.png
	std::ifstream file(filePath);
	std::string line;
	std::vector<AnimFrame> FrameDatas;
	
	std::string imagePath;
	int width, height, spriteCount, isFont, fontSize;
	
	while (std::getline(file, line)) {
		if (line.empty() || line[0] == '#')
			continue;

		std::istringstream iss(line);
		char type;
		iss >> type;

		if (type == 'a')
		{
			iss >> imagePath >> width >> height >> spriteCount >> isFont >> fontSize;
			std::string full_path = "assets/sprites/atlases/" + imagePath;
			atlasTexture  = LoadTexture(full_path.c_str());
			if (atlasTexture.id == 0) 
			{
				std::cerr << "Nie udało się załadować tekstury " << imagePath << std::endl;
				CloseWindow();
				return std::vector<AnimFrame>{};
			}
		}
		else if (type == 's') 	//s <nameId> <originX> <originY> <positionX> <positionY>
								//<sourceWidth> <sourceHeight> <padding>
								//<trimmed> <trimRecX> <trimRecY> <trimRecWidth> <trimRecHeight>
		{
			std::string nameId;
			AnimFrame frame;
			int originX, originY, positionX, positionY, sourceWidth, sourceHeight, padding, trimmed, trimRecX, trimRecY;
			int trimRecWidth, trimRecHeight;
			iss >> nameId 
				>> originX >> originY 
				>> positionX >> positionY 
				>> sourceWidth >> sourceHeight 
				>> padding >> trimmed 
				>> trimRecX >> trimRecY 
				>> trimRecWidth >> trimRecHeight;
				
			frame = PackToAnimFrame(nameId, originX, originY, positionX, positionY, sourceWidth, sourceHeight);

			FrameDatas.push_back(frame);
		}
	}
	
	return FrameDatas;
}

std::vector<rmn::Resource_manager::AnimData> rmn::Resource_manager::parseAnimsJSONFile(const std::string& filename)
{
	std::ifstream file(filename);
	nlohmann::json jsonData;
	file >> jsonData;

	std::vector<rmn::Resource_manager::AnimData> dataVector;

	for (const auto& item : jsonData) {
		AnimData data;
		data.name = item.value("name", "default_name");
		data.dRoutine = item.value("draw_routine", -1);;
		data.primaryFrameNames = item.value("pAnim", std::vector<std::string>{});//["pAnim"].get<std::vector<std::string>>();
		data.secondaryFrameNames = item.value("sAnim", std::vector<std::string>{});//["sAnim"].get<std::vector<std::string>>();
		dataVector.push_back(data);
	}
	
	for(AnimData anim : dataVector)
	{
		std::cout << anim.name << ' ' << anim.dRoutine << ' ';
		for(std::string str : anim.primaryFrameNames)
		{
			std::cout << str << ' ';
		}
		std::cout << '\t';
		for(std::string str : anim.secondaryFrameNames)
		{
			std::cout << str << ' ';
		}
		std::cout << '\n';
	}
	
	return dataVector;
}

void rmn::Resource_manager::LoadAndProcessSCTs(const std::string& weaons_file_path, const std::string& entities_file_path)
{
	LoadWeaponsJSONFile(weaons_file_path);
	LoadUnitsJSONFile(entities_file_path);
}

void rmn::Resource_manager::LoadUnitsJSONFile(const std::string& filename)
{
	std::ifstream file(filename);
	nlohmann::json jsonData;
	file >> jsonData;
	
	
	for (const auto& item : jsonData) {
		std::string _name;
		int _type;
		int _max_hp;
		std::string _my_anim;
		std::string _tech_req;
		int _price_per;
		
		//If unit
		std::string _weapon_name;
		float _speed;
		
		_name = item.value("name", "default_name");
		_type = item.value("type", 1);
		_max_hp = item.value("max_hp", 100);
		_my_anim = item.value("my_anim", "debug_anim");
		_tech_req = item.value("tech_req", "");
		_price_per = item.value("price_per", 0);
		
		//types: 0 - building, 1 - unit, ...
		if(_type == 0) //BUILDING
		{
			std::cout << "forging a building\tname " << _name << " max_hp " << _max_hp << " anim_name " << _my_anim << '\n'; 
			rmn::SCT_manager::Instance()->forge_building_SCT(_name, _max_hp, _my_anim, _tech_req, _price_per);
		}
		else if(_type == 1 || _type == 3 || _type == 5|| _type == 7) //UNIT
		{
			_weapon_name = item.value("weapon_name", "debug_weapon");
			_speed = item.value("speed", 2.0f);
			
			std::cout << "forging a unit\t\tname " << _name << " max_hp " << _max_hp << " anim_name " << _my_anim << " weapon " <<
				_weapon_name << " speed " << _speed << '\n';
			if(_type == 1)//UNIT
			{
				rmn::SCT_manager::Instance()->forge_unit_SCT(_name, _max_hp, _my_anim, _weapon_name, _speed, _tech_req, _price_per);
			}
			else if(_type == 3)//SUPPLY
			{
				rmn::SCT_manager::Instance()->forge_sply_unit_SCT(_name, _max_hp, _my_anim, _weapon_name, _speed, _tech_req, _price_per);
			}
			else if(_type == 5)//HEICOPTER
			{
				rmn::SCT_manager::Instance()->forge_fly_unit_SCT(_name, _max_hp, _my_anim, _weapon_name, _speed, _tech_req, _price_per);
			}
			else if(_type == 7)//ARTILLERY
			{
				rmn::SCT_manager::Instance()->forge_deployable_SCT(_name, _max_hp, _my_anim, _weapon_name, _speed, _tech_req, _price_per);
			}
		}
		else if(_type == 4)//PUMPJACK
		{
			std::cout << "forging a resource_mkr\tname " << _name << " max_hp " << _max_hp << " anim_name " << _my_anim << '\n'; 
			rmn::SCT_manager::Instance()->forge_rsrce_mkr_SCT(_name, _max_hp, _my_anim, _tech_req, _price_per);
		}
	}
}

void rmn::Resource_manager::LoadWeaponsJSONFile(const std::string& filename)
{
	std::ifstream file(filename);
	nlohmann::json jsonData;
	file >> jsonData;
	
	
	for (const auto& item : jsonData) {
		std::string _weapon_name;
		float _damage;
		float _range;
		float _rtime;
		int _beam_variant; //0 - Red beam, 1 - Green beam, 2 - Blue beam, 3 - machinegun beam
		
		
		_weapon_name = item.value("weapon_name", "default_name");
		_damage = item.value("damage", 25.0f);
		_range = item.value("range", 5.0f);
		_rtime = item.value("rel_time", 5.0f);
		_beam_variant = item.value("beam_variant", 0);
		
		std::cout << "forging a weapon\tname " << _weapon_name << " damage " << _damage << " reload_time " << _rtime <<
			" beam_var " << _beam_variant << '\n'; 
		SCT_manager::Instance()->forge_weapon_SCT(_weapon_name, _damage, _range, _rtime, _beam_variant);
	}
}

rmn::Resource_manager* rmn::Resource_manager::Instance()
{
	if (ms_instance == nullptr) {
		ms_instance = new rmn::Resource_manager{};
	}
	return ms_instance;
}

void rmn::Resource_manager::Release()
{
	delete ms_instance;
	ms_instance = nullptr;
}

