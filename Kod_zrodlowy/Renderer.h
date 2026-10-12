#pragma once
#include <vector>
#include <memory>
#include <unordered_map>
#include "raylib.h"
#include "Beam.h"
#include "Vect2.h"
#include "Entity_manager.h"
#include "Resource_manager.h"
#include "Draw_Routines.h"

namespace rmn
{

/// \brief rysuje wszystkie jednostki
class Renderer
{
	static Renderer* ms_instance;

private:
	Renderer(const Renderer&) = delete;
	Renderer& operator=(const Renderer&) = delete;
	Renderer(Renderer&&) = delete;
	Renderer& operator=(Renderer&&) = delete;
	
	int** map;
	int cols;
	int rows;
	int tileWidth;
	std::string textureFloor = "floor";//na razie hardcode
	std::string textureRock = "rock";
	Texture2D primaryAtlas;
	Texture2D secondaryAtlas;
	
	std::unordered_map<std::string, Animation> animations;
	
	bool draw_coords;
	
	std::vector<Beam*> active_beams;
	std::vector<std::weak_ptr<Entity>> active_entities;
	
	///\brief, rysuje animacje w na danej pozycji
	///\param animation_to_draw nazwa animacji do narysowania
	///\param position gdzie narysowac klatke (koordynaty w grze, nie na ekranie)
	///\param direction kierunek w jakim jednostka sie ostatnio przemieszczala
	///\param Tint kolor w jakim maja zostac pomalowane niektore elementy animacji
	///\param anim_time czas od poczatku animacji
	///\param anim_cond status animacji (czy stoi w miejscu, czy sie rusza, czy cos innego)
	void UniversalDrawAnimationFrame(std::string animation_to_draw, Vector2 position, Vect2 direction, Color Tint = WHITE, float anim_time = 0, int anim_cond = 0);
public:
	static Renderer* Instance();
	static void Release();
	void Setup(int _tileWidth = 32);
	void SetTileWidth(int _tileWidth);
	void DrawEverything();
	
	///\brief rysuje polprzezroczysta klatka animacji
	void DrawGhost(std::string animation_to_draw, Vector2 position, int alpha);
	
	///\brief tworzy kopie promienia od jednej do drogiej pozycji liczonych w koordynatach ekranu
	void Conjure_beam(Beam* spawned_beam_ptr, Vector2 _from, Vector2 _to);
	///\brief tworzy kopie promienia od jednej do drogiej pozycji liczonych w koordynatach swiata gry
	void Conjure_beam(Beam* spawned_beam_ptr, Vect2 _from, Vect2 _to);
	
	///\brief wlacza i wylacza wyswietlanie koordynatow terenu
	void Set_draw_coords(bool var);
	///\brief wlacza i wylacza wyswietlanie koordynatow terenu
	void Set_draw_coords();
	
	///\brief dodaje Entity do rysowanych
	void AddNewEntityToDrawList(std::weak_ptr<Entity> new_entity);
	
	int GetTileWidth()
	{
		return tileWidth;
	}
private:
	void DrawBackground();
	void DrawUnits();
	void DrawBeams();
	Renderer();
	~Renderer();

};

}

