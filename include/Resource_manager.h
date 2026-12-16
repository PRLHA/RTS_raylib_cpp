#pragma once
#include "raylib.h"
#include <unordered_map>
#include <string>
#include <vector>
#include <memory>

namespace rmn
{

struct AnimFrame {
	std::string name;
	Rectangle source;
	Vector2 origin;
};

struct Animation {
	int drawRoutine;
	std::vector<AnimFrame> primaryFrames;
	std::vector<AnimFrame> secondaryFrames;
};

class Resource_manager
{
	static Resource_manager* ms_instance;
	
private:
	Resource_manager(const Resource_manager&) = delete;
	Resource_manager& operator=(const Resource_manager&) = delete;
	Resource_manager(Resource_manager&&) = delete;
	Resource_manager& operator=(Resource_manager&&) = delete;
	
	Texture2D primaryAtlas;
	Texture2D secondaryAtlas;
	
	
	std::unordered_map<std::string, Animation> animations;
	std::vector<rmn::AnimFrame> LoadAtlas(const std::string& filePath,  Texture2D& atlasTexture);
	AnimFrame PackToAnimFrame(std::string nameId, int originX, int originY, int positionX, int positionY, int sourceWidth, int sourceHeight);
	void ParseAnimsFile(const std::string& animsFilePath);
	
	void AddFrame();
	
	void LoadUnitsJSONFile(const std::string& filename);
	void LoadWeaponsJSONFile(const std::string& filename);
	
public:
	static Resource_manager* Instance();
	static void Release();
	
	struct AnimData { 	//wiem ze mozna to lepiej zrobic, niz po prostu struktura publiczna ale to i tak
						//wywola sie tylko raz podczas dzialania programu
		std::string name;
		int dRoutine;
		std::vector<std::string> primaryFrameNames;
		std::vector<std::string> secondaryFrameNames;
	};
	
	std::vector<rmn::Resource_manager::AnimData> parseAnimsJSONFile(const std::string& filename);
	
	void LoadAndProcessAtlas(const std::string& atlas1path, const std::string& atlas2path, const std::string& animsFilePath);
	void DebugDisplaySprite(int spriteIX);
	void DebugDisplayAnim(std::string animIX, int frameIX, float posX, float posY);
	
	///\brief pobiera przez referencje atlasy animacji
	void GetBothAtlases(Texture2D& _primaryAtlas, Texture2D& _secondaryAtlas);
	///\brief zwraca mape animacji
	std::unordered_map<std::string, Animation> GetAnimationMap();
	
	///\brief ladoje pliki broni i entities i tworzy ich template'y
	void LoadAndProcessSCTs(const std::string& weaons_file_path, const std::string& entities_file_path);
private:
	Resource_manager();
	~Resource_manager();

};

}

