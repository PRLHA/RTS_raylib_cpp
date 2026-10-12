#pragma once
#include "raylib.h"
#include "Vect2.h"
#include "Entity_manager.h"
#include "Entity.h"
#include "Order.h"
#include "Player.h"
#include "Game_manager.h"

namespace rmn
{

class GUI
{
private:
	static GUI* ms_instance;
	GUI(const GUI&) = delete;
	GUI& operator=(const GUI&) = delete;
	GUI(GUI&&) = delete;
	GUI& operator=(GUI&&) = delete;
	int tileWidth = 16;
	
	Order::ORDER_TYPE order_type;
	Color ColorPicker000Value = { 255, 255, 0, 255 };
	
	std::string prompt = "";
public:
	static GUI* Instance();
	static void Release();
	
	///\brieg zczytuje inputy i klikniecia
	void update_gui();
	void Setup();
	std::string desired_building_type = ""; //replace string with Entity
	void Request_spawn_desired_bulding(Vector2 position);
	
	void Enter_building_mode(std::string building_to_construct);
	void Exit_building_mode(bool construct_building = false, Vector2 position = Vector2{0, 0});
	
	///\brieg gui wyswietlane przed rozpoczeciem gry
	bool startup_gui(int &R, int &G, int &B, bool &DropdownBox012EditMode, int &DropdownBox012Active);
	///\brieg gui wyswietlane zwyciestwie/porazce
	bool eog_gui(bool is_victor);
	
	void Print_prompt(std::string);

private:
	GUI();
	~GUI();
	protected:
	void OnLeftClick(Vector2 position);
	void OnLeftDoubleClick(Vector2 position);
	void OnRightClick(Vector2 position);
	void OnRightDoubleClick(Vector2 position);
	void OnDrag(Vector2 start, Vector2 end);
	void OnDragCompleted(Vector2 start, Vector2 end);
	double LeftClickStart;
	double LeftDoubleClickStart;
	double RightClickStart;
	double RightDoubleClickStart;
	bool dragging;
	bool LeftClickDetected;
	bool RightClickDetected;
	Vector2 startDragPosition;
	
	bool DrawHUD();
	void Process_building_mode(Vector2 position);
	bool is_in_building_mode = false;
	std::string desired_building_anim;
	
	const double clickThreshold = 0.25; //wszystko w sekundach
	const double doubleClickThreshold = 0.5;
	const float dragThreshold = 5.0f;
};

}

