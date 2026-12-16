#include <iostream>
#include <memory>
#include "include/Vect2.h"
#include "include/Entity.h"
#include "include/Entity_manager.h"
#include "include/SCT_manager.h"
#include "include/GUI.h"
#include "include/Renderer.h"
#include "include/Player.h"
#include "include/Game_manager.h"
#include "include/Resource_manager.h"
#include "include/raylib.h"

#include "include/Navigation_manager.h"
#include "include/Beam.h"
#include "include/Weapon.h"
/* run this program using the console pauser or add your own getch, system("pause") or input loop */

#include "include/easing_functions.h"

int main(int argc, char** argv) {
	
	rmn::Entity_manager* ent_men = rmn::Entity_manager::Instance();
	rmn::SCT_manager* sct_men = rmn::SCT_manager::Instance();
	rmn::GUI* gui = rmn::GUI::Instance();
	rmn::Renderer* renderer = rmn::Renderer::Instance();
	rmn::Game_manager* game_men = rmn::Game_manager::Instance();
	rmn::Resource_manager* res_men = rmn::Resource_manager::Instance();
	//rmn::Player* localPlayer = new rmn::Player(true); //przeniesc to do game managera
	
	cout << GetWorkingDirectory() << endl;
	
	const int screenWidth = 1300;//800;
	const int screenHeight = 900;//600;
	
	srand (time(0));
	
	InitWindow(screenWidth, screenHeight, "Projekt wersja 2");
	
	
	
	game_men->Create_local_player();
	Color _clr = GREEN;
	game_men->set_player_color(_clr.r, _clr.g, _clr.b);
	game_men->Award_funds_to_player(200);
	
	_clr = BLUE;
	game_men->Create_computer_player();
	game_men->set_player_color(_clr.r, _clr.g, _clr.b, 1);
	
	rmn::Entity* ent_to_spawn;
	std::string spawn_name;
	
	rmn::Beam* bm;
	bm = new rmn::Beam(GREEN, 0.5f);
	
	rmn::Navigation_manager::Instance()->print_map();
	int _w, _k;
	//std::cin.get();
	//int** map =
	rmn::Navigation_manager::Instance()->get_map(_w, _k);
	//cin.get();
	res_men->LoadAndProcessAtlas("assets/data/atlas_main.rtpa", "assets/data/atlas_masc.rtpa", "assets/data/anims.json");
	renderer->Setup(32);
	gui->Setup();
	
	res_men->LoadAndProcessSCTs("assets/data/weapons.json", "assets/data/entities.json");
	
	std::cout << "\n\n\n\n\n";
	
	//start screen
	bool game_start = false;
	bool DropdownBox012EditMode = false;
    int difficulty = 0;
	while(!WindowShouldClose() && !game_start)
	{
		BeginDrawing();
		ClearBackground(RAYWHITE);
		int R, G, B;
		game_start =  gui->startup_gui(R, G, B, DropdownBox012EditMode, difficulty);
		game_men->set_player_color(R, G, B);
		EndDrawing();
	}
	
	//std::vector<rmn::Resource_manager::AnimData> test =  res_men->parseJSONFile("assets/data/anims.json");
	
	sct_men->get_that_entity("constructor", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(5, 3), 0);
	sct_men->get_that_entity("pumpjack", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(8, 3), 0);
	
	sct_men->get_that_entity("constructor", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(26, 22), 1);
	sct_men->get_that_entity("artillery", ent_to_spawn);
	if(difficulty > 0)
		ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(17, 22), 1);
	sct_men->get_that_entity("heavy_tank", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(18, 20), 1);
	
	if(difficulty > 0)
		sct_men->get_that_entity("heavy_tank", ent_to_spawn);
	else
		sct_men->get_that_entity("light_tank", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(19, 20), 1);
	sct_men->get_that_entity("heavy_tank", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(22, 19), 1);
	if(difficulty > 0)
		sct_men->get_that_entity("heavy_tank", ent_to_spawn);
	else
		sct_men->get_that_entity("light_tank", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(24, 19), 1);
	sct_men->get_that_entity("artillery", ent_to_spawn);
	if(difficulty > 0)
		ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(25, 22), 1);
	sct_men->get_that_entity("heavy_tank", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(17, 18), 1);
	sct_men->get_that_entity("heavy_tank", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(6, 18), 1);
	sct_men->get_that_entity("heavy_tank", ent_to_spawn);
	if(difficulty > 0)
		ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(29, 3), 1);
	
	
	sct_men->get_that_entity("airfield", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(28, 22), 1);
	sct_men->get_that_entity("pumpjack", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(30, 22), 1);
	sct_men->get_that_entity("pumpjack", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(12, 22), 1);
	sct_men->get_that_entity("barracks", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(12, 21), 1);
	sct_men->get_that_entity("factory", ent_to_spawn);
	ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(31, 17), 1);
	/*17 22 arty
18 20 htnk
19 20 htnk
22 19 htnk
24 19 htnk
25 22 arty
17 18 htnk

6 18 htank

29 3 htank

28 22 afld
30 22 oil
12 22 oil
12 21 brax
31 17 fact*/
	
	difficulty++;
	ent_men->set_difficulty(difficulty);
	game_men->Start_game();
	int victor = -1;
	while(!WindowShouldClose() && victor < 0)
	{
		/*if(IsKeyPressed(KEY_SPACE))
		{
			sct_men->get_that_entity("light_tank", ent_to_spawn);
			ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(GetMouseX()/renderer->GetTileWidth(), GetMouseY()/renderer->GetTileWidth()), 0);
			cout << GetMouseX()/renderer->GetTileWidth() << ' ' << GetMouseY()/renderer->GetTileWidth() << '\n';
			cout << "spawned\n";
		}
		if(IsKeyPressed(KEY_F))
		{
			sct_men->get_that_entity("light_tank", ent_to_spawn);
			ent_men->Spawn_entity(*ent_to_spawn, rmn::Vect2(GetMouseX()/renderer->GetTileWidth(), GetMouseY()/renderer->GetTileWidth()), 1);
			cout << GetMouseX()/renderer->GetTileWidth() << ' ' << GetMouseY()/renderer->GetTileWidth() << '\n';
			cout << "spawned\n";
		}
		if(IsKeyPressed(KEY_B))
		{
			ent_men->Spawn_wave_and_attack(1);
			//gui->Request_spawn_desired_bulding(GetMousePosition());
		}
		if(IsKeyPressed(KEY_E))
		{
			rmn::Vect2 mouse_pos (GetMouseX()/renderer->GetTileWidth(), GetMouseY()/renderer->GetTileWidth());
			ent_men->Damage_entities_in_area(mouse_pos, 50);
		}
		if(IsKeyPressed(KEY_M))
		{
			game_men->Award_funds_to_player(1000);
			std::cout << "funds - " << game_men->Get_local_player_funds() << '\n';
		}
		if(IsKeyPressed(KEY_R))
		{
			//std::cout << "RAY" << GetMouseX() << '\n';
			renderer->Conjure_beam(bm, Vector2{0.0f,0.0f}, Vector2{(float)GetMouseX(), (float)GetMouseY()});
		}
		if(IsKeyPressed(KEY_ONE))
		{
			renderer->Set_draw_coords();
		}
		
		if(IsMouseButtonReleased(MOUSE_BUTTON_RIGHT))
		{
			   rmn::Vect2 mouse_pos (GetMouseX()/texture1.width, GetMouseY()/texture1.height);
			   std:: cout << "lll " << mouse_pos.x << "   " << mouse_pos.y << '\n';
			   rmn::Order ord(rmn::Order::ORDER_TYPE::MOVE, mouse_pos, nullptr);
			   ent_men->pass_orders(ord);
		}*/
		
		if(IsKeyPressed(KEY_GRAVE))
		{
			game_men->Listen_for_command();
		}
		
		ent_men->Update();
		
		BeginDrawing();
		ClearBackground(RAYWHITE);
		renderer->DrawEverything();
		//ent_men->draw_entities(texture_tank, texture_building, texture_buildingB, texture_buildingC, side);
		if(victor == -1)
		{
			gui->update_gui();
		}
		
		EndDrawing();
		
		victor = game_men->get_victor();
	}
	
	bool failed = true;
	if(victor == game_men->Get_local_player_ix())
	{
		failed = false;
	}
	bool close = false;
	while(!WindowShouldClose() && !close)
	{
		
		BeginDrawing();
		ClearBackground(RAYWHITE);
		close = gui->eog_gui(failed);
		EndDrawing();
	}
	//end screen
	
	delete bm;
	ent_men->Release();
	cout << "Entity_manager offline\n";
	//cin.get();
	sct_men->Release();// <- destruktor jest popsuty
	cout << "SCT_manager offline\n";
	//cin.get();
	gui->Release();
	cout << "GUI offline\n";
	//cin.get();
	renderer->Release();
	cout << "Renderer offline\n";
	//cin.get();
	game_men->Release();
	cout << "Game_manager offline\n";
	//cin.get();
	res_men->Release();
	cout << "Resource_manager offline\n";
	//cin.get();
	return 0;
}

//gra autorstwa Marka Niedzwieckiego
//100 krotne dzieki dla pana Micha(l)a Osi(n)skiego, za pomoc przy debugowaniu!