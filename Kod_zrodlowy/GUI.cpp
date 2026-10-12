#include "GUI.h"
#include "raymath.h"
#include "Renderer.h"
#include "Navigation_manager.h"
#include <iostream>
//Potrzebna komenda do konwersji z scr coords na game coordss

#define RAYGUI_IMPLEMENTATION

#include "raygui.h"
//#include "guistyle/GUI_style.h"

rmn::GUI* rmn::GUI::ms_instance{ nullptr };

rmn::GUI::GUI()
{
}

rmn::GUI::~GUI()
{
}

rmn::GUI* rmn::GUI::Instance()
{
	if (ms_instance == nullptr) {
		ms_instance = new rmn::GUI{};
	}
	return ms_instance;
}

void rmn::GUI::Release()
{
	delete ms_instance;
	ms_instance = nullptr;
}

void rmn::GUI::Print_prompt(std::string prt)
{
	prompt = prt;
}

bool rmn::GUI::startup_gui(int &R, int &G, int &B, bool &DropdownBox012EditMode, int &DropdownBox012Active)
{
	Vector2 anchor01 = { 256, 152 };
	GuiSetStyle(DEFAULT, TEXT_SIZE, 12);
	GuiColorPicker((Rectangle){ anchor01.x + 256, anchor01.y + 240, 96, 96 }, NULL, &ColorPicker000Value);
	GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + -24, 120, 24 }, "Witaj Generale,");
	GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + 0, 376, 24 }, "Twoim zadaniem jest oczyszczenie terenu z wrogich sil.");
	GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + 24, 464, 24 }, "Najszybszym sposobem na osiagniecie tego celu jest zniszczenie");
	GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + 48, 464, 24 }, "wrogiej kwatery glownej.");
	GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + 72, 424, 24 }, "Badz czujny, wrog zamierza zrobic to samo.");
	GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + 96, 424, 24 }, "Jesli twoja baza upadnie, przegrasz!");
	GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + 144, 368, 24 }, "Masz dowolnosc wyboru kamuflazu dla swoich wojsk, ale");
	GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + 192, 392, 24 }, "Wrogie sily beda korzystac z niebieskiego kamuflazu");
	GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + 168, 376, 24 }, "postaraj sie wybrac kolor rozny od kamuflazu wroga.");
	GuiLabel((Rectangle){ anchor01.x + 448, anchor01.y + 192, 120, 24 }, "Wrogi kamoflaz");
	DrawRectangle( anchor01.x + 448, anchor01.y + 212, 45, 45 ,BLUE);
	bool Button011Pressed = GuiButton((Rectangle){ anchor01.x + 72, anchor01.y + 224, 120, 24 }, "JESTEM GOTOWY!");
	
	GuiLabel((Rectangle){ 704, 250, 150, 24 }, "Wybierz poziom trudnosci");
	if (GuiDropdownBox((Rectangle){ 704, 270, 120, 24 }, "NORMALNY;TRUDNY;B_TRUDNY", 
		&DropdownBox012Active, DropdownBox012EditMode)) DropdownBox012EditMode = !DropdownBox012EditMode;
	R = ColorPicker000Value.r;
	G = ColorPicker000Value.g;
	B = ColorPicker000Value.b;
	return Button011Pressed;
}

bool rmn::GUI::eog_gui(bool is_victor)
{
	Vector2 anchor01 = { 256, 152 };
	if(is_victor)
	{
		GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + -24, 352, 24 }, "Wrogie sily sie wycofuja!");
		GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + 0, 476, 24 }, "Moje gratulacje, awans i medal macie w kieszeni.");
		GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + 24, 464, 24 }, "Odmaszerowac!");
	}
	else
	{
		GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + -24, 352, 24 }, "Zostalismy pokonani!");
		GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + 0, 476, 24 }, "Wrogowie przejeli pelna kontrole nad obszarem.");
		GuiLabel((Rectangle){ anchor01.x + 56, anchor01.y + 24, 672, 24 }, 
			"Jeszcze nie wszystko stracone generale, dorwiemy ich natepnym razem!");
	}
	if (GuiButton((Rectangle){ anchor01.x + 56, anchor01.y + 88, 120, 24 }, "Koniec gry"))
	{
		return true;
	}
	return false;
}

bool rmn::GUI::DrawHUD()
{
	//DrawText(TextFormat("Funds: %02i", Game_manager::Instance()->Get_local_player_funds()), 25, 25, 40, BLUE);
	
	Vector2 MAIN_ANCHOR = { 940, 740 };
    Vector2 BUILDINGS_BAR = { 72, 520 }; //160
    Vector2 UNITS_BAR = { 72, 472 }; //112
    
    bool BRAX_BTNPressed = false;
    bool FCTRY_BTNPressed = false;
    bool A_FLD_BTNPressed = false;
	bool PJACK_BTNPressed = false;
    bool IFTRY_BTNPressed = false; //jest to zrobione absolutnie najgorszym hardcode
    bool FLAME_BTNPressed = false; //w przyszlosci zostanie to zastapione proceduralnym gui
    bool SPLY_BTNPressed = false;
    bool TANK_BTNPressed = false;
    bool HTANK_BTNPressed = false;
    bool MECH_BTNPressed = false;
    bool ARTY_BTNPressed = false;
    bool HELO_BTNPressed = false;
    bool RNGR_BTNPressed = false;
    bool EXO_BTNPressed = false;
	
	GuiSetStyle(DEFAULT, TEXT_SIZE, 40); 
	GuiLabel((Rectangle){ MAIN_ANCHOR.x + 56, MAIN_ANCHOR.y + 48, 268, 32 },
		TextFormat("Funds: %05i", Game_manager::Instance()->Get_local_player_funds()));
	
	
	GuiSetStyle(DEFAULT, TEXT_SIZE, 18); 
	GuiGroupBox((Rectangle){ UNITS_BAR.x + 0, UNITS_BAR.y + 376, 744, 48 }, "Units");
	BRAX_BTNPressed = GuiButton((Rectangle){ BUILDINGS_BAR.x + 16, BUILDINGS_BAR.y + 272, 64, 32 }, "BRAX"); 
	FCTRY_BTNPressed = GuiButton((Rectangle){ BUILDINGS_BAR.x + 88, BUILDINGS_BAR.y + 272, 64, 32 }, "FCTRY"); 
	A_FLD_BTNPressed = GuiButton((Rectangle){ BUILDINGS_BAR.x + 160, BUILDINGS_BAR.y + 272, 64, 32 }, "A_FLD"); 
	PJACK_BTNPressed = GuiButton((Rectangle){ BUILDINGS_BAR.x + 232, BUILDINGS_BAR.y + 272, 64, 32 }, "pJACK"); 
	IFTRY_BTNPressed = GuiButton((Rectangle){ UNITS_BAR.x + 16, UNITS_BAR.y + 384, 64, 32 }, "IFTRY"); 
	FLAME_BTNPressed = GuiButton((Rectangle){ UNITS_BAR.x + 88, UNITS_BAR.y + 384, 64, 32 }, "FLAME"); 
	SPLY_BTNPressed = GuiButton((Rectangle){ UNITS_BAR.x + 304, UNITS_BAR.y + 384, 64, 32 }, "SPLY"); 
	TANK_BTNPressed = GuiButton((Rectangle){ UNITS_BAR.x + 376, UNITS_BAR.y + 384, 64, 32 }, "TANK"); 
	HTANK_BTNPressed = GuiButton((Rectangle){ UNITS_BAR.x + 448, UNITS_BAR.y + 384, 64, 32 }, "hTANK"); 
	MECH_BTNPressed = GuiButton((Rectangle){ UNITS_BAR.x + 520, UNITS_BAR.y + 384, 64, 32 }, "MECH"); 
	ARTY_BTNPressed = GuiButton((Rectangle){ UNITS_BAR.x + 592, UNITS_BAR.y + 384, 64, 32 }, "ARTY"); 
	HELO_BTNPressed = GuiButton((Rectangle){ UNITS_BAR.x + 664, UNITS_BAR.y + 384, 64, 32 }, "HELO"); 
	RNGR_BTNPressed = GuiButton((Rectangle){ UNITS_BAR.x + 160, UNITS_BAR.y + 384, 64, 32 }, "RNGR"); 
	EXO_BTNPressed = GuiButton((Rectangle){ UNITS_BAR.x + 232, UNITS_BAR.y + 384, 64, 32 }, "EXO"); 
	GuiGroupBox((Rectangle){ BUILDINGS_BAR.x + 0, BUILDINGS_BAR.y + 264, 312, 48 }, "Buildings");
	
	GuiLabel((Rectangle){ MAIN_ANCHOR.x - 536, MAIN_ANCHOR.y + 48, 568, 32 }, prompt.c_str());
	
	Vector2 COMMAND_BAR = { 500, 472 };
	bool ATTACK_BTNPressed = false;
	bool STOP_BTNPressed = false;
	bool MAKE_PRIMARY_BTNPressed = false;
	
	
	if(order_type == Order::ORDER_TYPE::ATTACK)
	{
		DrawRectangle(COMMAND_BAR.x + 587, COMMAND_BAR.y + 379, 74, 42, RED);
	}
	ATTACK_BTNPressed = GuiButton((Rectangle){ COMMAND_BAR.x + 592, COMMAND_BAR.y + 384, 64, 32 }, "ATCK"); 
	STOP_BTNPressed = GuiButton((Rectangle){ COMMAND_BAR.x + 664, COMMAND_BAR.y + 384, 64, 32 }, "HALT"); 
	//MAKE_PRIMARY_BTNPressed = GuiButton((Rectangle){ COMMAND_BAR.x + 232, COMMAND_BAR.y + 384, 64, 32 }, "EXO"); 
	
	if(BRAX_BTNPressed || FCTRY_BTNPressed || A_FLD_BTNPressed || PJACK_BTNPressed || IFTRY_BTNPressed || FLAME_BTNPressed
	|| SPLY_BTNPressed || TANK_BTNPressed || HTANK_BTNPressed || MECH_BTNPressed || ARTY_BTNPressed || HELO_BTNPressed
	|| RNGR_BTNPressed || EXO_BTNPressed || ATTACK_BTNPressed || STOP_BTNPressed || MAKE_PRIMARY_BTNPressed)
	{
		if(TANK_BTNPressed)
		{
			Enter_building_mode("light_tank");
		}
		else if(BRAX_BTNPressed)
		{
			Enter_building_mode("barracks");
		}
		else if(MECH_BTNPressed)
		{
			Enter_building_mode("mech");
		}
		else if(FCTRY_BTNPressed)
		{
			Enter_building_mode("factory");
		}
		else if(A_FLD_BTNPressed)
		{
			Enter_building_mode("airfield");
		}
		else if(PJACK_BTNPressed)
		{
			Enter_building_mode("pumpjack");
		}
		else if(IFTRY_BTNPressed)
		{
			Enter_building_mode("rifleman");
		}
		else if(FLAME_BTNPressed)
		{
			Enter_building_mode("flame_trooper");
		}
		else if(SPLY_BTNPressed)
		{
			Enter_building_mode("supply_truck");
		}
		else if(HTANK_BTNPressed)
		{
			Enter_building_mode("heavy_tank");
		}
		else if(ARTY_BTNPressed)
		{
			Enter_building_mode("artillery");
		}
		else if(RNGR_BTNPressed)
		{
			Enter_building_mode("ranger");
		}
		else if(HELO_BTNPressed)
		{
			Enter_building_mode("helicopter");
		}
		else if(EXO_BTNPressed)
		{
			Enter_building_mode("exoskeleton");
		}
		else if (ATTACK_BTNPressed)
		{
			if(order_type != Order::ORDER_TYPE::ATTACK)
			{
				//std::cout << "Rip & tear!\n";
				order_type = Order::ORDER_TYPE::ATTACK;
			}
			else
			{
				order_type = Order::ORDER_TYPE::MOVE;
			}
		}
		else if (STOP_BTNPressed)
		{
			Order ord(rmn::Order::ORDER_TYPE::HALT, Vect2::zeros(), std::weak_ptr<Entity>());
			Entity_manager::Instance()->pass_orders(ord);
		}
		
		return true;
	}
	
	return false;
}

void rmn::GUI::Setup()
{
	tileWidth = Renderer::Instance()->GetTileWidth();
	//GuiLoadStyle("assets/data/GUI_style.rgs");
	GuiLoadStyleDefault();
}

void rmn::GUI::update_gui()//Glowna petelka GUI
{
	//Wykrywa Klik, Podw. Klik i Przeciaganie
	
	Vector2 mousePosition = GetMousePosition();
	
	if(is_in_building_mode)
	{
		Process_building_mode(mousePosition);
	}
	
	//rysowanie
	if(DrawHUD())//jesli jakies przyciski UI zostaly klikniete, nie rejestruj tego jako rozkazu dla jednostki
	{
		return;
	}
	
	//LPM
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
		LeftClickStart = GetTime();
		startDragPosition = mousePosition;
		LeftClickDetected = false;
	}
	if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
		double elapsedTime = GetTime() - LeftClickStart;
		double doubleClickTime = GetTime() - LeftDoubleClickStart;

		if (elapsedTime < clickThreshold) {
			if (doubleClickTime < doubleClickThreshold) {
				OnLeftDoubleClick(mousePosition);
				LeftDoubleClickStart = 0;
			} else {
				LeftClickDetected = true;
				LeftDoubleClickStart = GetTime();
			}
		}
		else if(dragging)
		{
			OnDragCompleted(startDragPosition, mousePosition);
		}
		dragging = false;
	}
	if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
		if (Vector2Distance(startDragPosition, mousePosition) > dragThreshold)
		{
			dragging = true;
			OnDrag(startDragPosition, mousePosition);
		}
	}
	if (LeftClickDetected && !dragging) {
		OnLeftClick(mousePosition);
		LeftClickDetected = false;
	}
	
	
	//PPM
	if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
		RightClickStart = GetTime();
		startDragPosition = mousePosition;
		RightClickDetected = false;
	}
	if (IsMouseButtonReleased(MOUSE_RIGHT_BUTTON)) {
		double elapsedTime = GetTime() - RightClickStart;
		double doubleClickTime = GetTime() - RightDoubleClickStart;

		if (elapsedTime < clickThreshold) {
			if (doubleClickTime < doubleClickThreshold) {
				OnRightDoubleClick(mousePosition);
				RightDoubleClickStart = 0;
			} else {
				RightClickDetected = true;
				RightDoubleClickStart = GetTime();
			}
		}
	}
	if (RightClickDetected && !dragging) {
		OnRightClick(mousePosition);
		RightClickDetected = false;
	}
	
	
	
	if (IsKeyPressed(KEY_A))
	{
		if(order_type != Order::ORDER_TYPE::ATTACK)
		{
			//std::cout << "Rip & tear!\n";
			order_type = Order::ORDER_TYPE::ATTACK;
		}
		else
		{
			order_type = Order::ORDER_TYPE::MOVE;
		}
	}
	if(IsKeyPressed(KEY_S))
	{
		Order ord(rmn::Order::ORDER_TYPE::HALT, Vect2::zeros(), std::weak_ptr<Entity>());
		Entity_manager::Instance()->pass_orders(ord);
	}
}

void rmn::GUI::Enter_building_mode(std::string building_to_construct)
{
	if(is_in_building_mode)
	{
		Exit_building_mode();
	}
	is_in_building_mode = true;
	desired_building_type = building_to_construct;
	Entity* ent_to_spawn;
	if(!SCT_manager::Instance()->get_that_entity(desired_building_type, ent_to_spawn))
	{
		is_in_building_mode = false;
		std::cout << "no SCT found!\n";
		return;
	}
	
	if(ent_to_spawn->my_type() == 1 && ent_to_spawn->get_tech_req() != "")
	{
		Exit_building_mode(true);
	}
	
	desired_building_anim = ent_to_spawn->get_my_anim();
}

void rmn::GUI::Process_building_mode(Vector2 position)
{
	Vector2 in_game_pos = {round(position.x/tileWidth), round(position.y/tileWidth)};
	Renderer::Instance()->DrawGhost(desired_building_anim, in_game_pos, 180);
}

void rmn::GUI::Exit_building_mode(bool construct_building, Vector2 position)
{
	if(position.x > 39*32 || position.y > 22*32)//hardcode
	{
		is_in_building_mode = false;
		return;
	}
	if(construct_building)
		Request_spawn_desired_bulding(position);
	is_in_building_mode = false;
}

void rmn::GUI::Request_spawn_desired_bulding(Vector2 position)
{
	Entity* ent_to_spawn;
	SCT_manager::Instance()->get_that_entity(desired_building_type, ent_to_spawn);
	std::weak_ptr<Entity> tech_ptr;
	if(!Game_manager::Instance()->get_any_player_technology(ent_to_spawn->get_tech_req(), tech_ptr))
	{
		//std::cout << "cant spawn - no tech\n";
		Print_prompt("nie mamy takiej technologii, potrzebujemy " + ent_to_spawn->get_tech_req() + '!');
		return;
	}
	
	rmn::Vect2 in_game_pos;
	if(ent_to_spawn->my_type() == 1 && ent_to_spawn->get_tech_req() != "")
	{
		std::cout << "spawning a unit\n";
		in_game_pos = tech_ptr.lock()->get_position();
	}
	else //type 2 - building (or debug unit)
	{
		std::cout << "spawning a building\n";
		in_game_pos = Vect2(round(position.x/tileWidth), round(position.y/tileWidth));
		if(!Entity_manager::Instance()->Get_closest_entity_of_type(in_game_pos, 0.25f, 2).expired())
		{
			//std::cout << "cant spawn - area obstructed\n";
			Print_prompt("nie mozemy tu budowac, kolizja z budynkiem");
			return;
		}
		if(Entity_manager::Instance()->Get_closest_allied_entity_of_type(in_game_pos, 4.25f, 
			Game_manager::Instance()->Get_local_player_ix(), 2).expired())
		{
			//std::cout << "cant spawn - too far from own buildings\n";
			Print_prompt("za daleko od innych budynkow");
			return;
		}
		if(!Navigation_manager::Instance()->get_is_traversable(in_game_pos))
		{
			//std::cout << "cant spawn - natural blockage\n";
			Print_prompt("nie mozemy tu budowac, tu sa skaly");
			return;
		}
	}
	
	if(!Game_manager::Instance()->Check_and_pay_any_player(ent_to_spawn->get_price_per())) //replace with something else;
	{
		//std::cout << "cant spawn - no funds\n";
		Print_prompt("za malo funduszy");
		return;
	}
	
	if(ent_to_spawn->my_type() == 1 && ent_to_spawn->get_tech_req() != "")
	{
		//std::cout << "spawning a unit\n";
		Print_prompt("jednostka gotowa");
		in_game_pos = tech_ptr.lock()->get_position();
	}
	else
	{
		Print_prompt("budynek gotowy");
		in_game_pos = Vect2(round(position.x/tileWidth), round(position.y/tileWidth));
	}
	
	int local_plr = Game_manager::Instance()->Get_local_player_ix();//rmn::Vect2(GetMouseX()/tileWidth, GetMouseY()/tileWidth)
	Entity_manager::Instance()->Spawn_entity(*ent_to_spawn, in_game_pos, local_plr);
	std::cout << GetMouseX()/tileWidth << ' ' << GetMouseY()/tileWidth << '\n';
	//std::cout << "building constructed\n";
}

void rmn::GUI::OnLeftClick(Vector2 position)
{
	if(is_in_building_mode)
	{
		Exit_building_mode(true, position);
		return;
	}
	rmn::Vect2 in_game_pos (position.x/tileWidth, position.y/tileWidth);
	rmn::Entity_manager::Instance()->Select_entities(in_game_pos, Game_manager::Instance()->Get_local_player_ix());
	//std::cout << "left click detected at:" << in_game_pos.x << '\t' << in_game_pos.y << '\n';
}

void rmn::GUI::OnLeftDoubleClick(Vector2 position)
{
	rmn::Vect2 in_game_pos (position.x/tileWidth, position.y/tileWidth);
	//std::cout << "left double click detected at:" << in_game_pos.x << '\t' << in_game_pos.y << '\n';
}

void rmn::GUI::OnRightClick(Vector2 position)
{
	if(is_in_building_mode)
	{
		Exit_building_mode();
		return;
	}
	Vect2 in_game_pos ((int)position.x/tileWidth, (int)position.y/tileWidth);
	//std::cout << "right click detected at:" << in_game_pos.x << '\t' << in_game_pos.y << '\n';
	std::cout << (order_type == Order::ORDER_TYPE::ATTACK);
	
	if(order_type == Order::ORDER_TYPE::MOVE)//replac with order type blank (CONTEXT ATTACK)
	{
		std::weak_ptr<Entity> tgt = Entity_manager::Instance()->Get_closest_entity(in_game_pos);
		
		if(!tgt.expired())
		{
			auto ptr = tgt.lock();
			if(ptr->owner_id != Game_manager::Instance()->Get_local_player_ix())
			{
				Print_prompt("zniszczymy ten cel");
				order_type = Order::ORDER_TYPE::ATTACK;
			}
		}
	}
	
	if(order_type == Order::ORDER_TYPE::ATTACK)
	{
		std::weak_ptr<Entity> tgt = Entity_manager::Instance()->Get_closest_entity(in_game_pos, 1.8f);
		if(!tgt.expired())
		{
			Order ord(rmn::Order::ORDER_TYPE::ATTACK, in_game_pos, tgt);
			Entity_manager::Instance()->pass_orders(ord);
			
			auto ptr = tgt.lock();
			Print_prompt("zniszczymy ten cel");
			//std::cout << "attacking " << ptr->name << " as ordered\n";
		}
		else
		{
			Order ord(rmn::Order::ORDER_TYPE::A_MOVE, in_game_pos, tgt);
			Entity_manager::Instance()->pass_orders(ord);
			Print_prompt("przejmiemy ta pozycje");
			//std::cout << "no target in sight\n";
		}
		order_type = Order::ORDER_TYPE::MOVE;
	}
	else //to be fixed
	{
		Order ord(rmn::Order::ORDER_TYPE::MOVE, in_game_pos, std::weak_ptr<Entity>());
		Entity_manager::Instance()->pass_orders(ord);
		//std::cout << "proceeding\n";
		Print_prompt("ruszamy");
	}
}

void rmn::GUI::OnRightDoubleClick(Vector2 position)
{
	rmn::Vect2 in_game_pos (position.x/tileWidth, position.y/tileWidth);
	//std::cout << "right double click detected at:" << in_game_pos.x << '\t' << in_game_pos.y << '\n';
}

void rmn::GUI::OnDrag(Vector2 start, Vector2 end)
{
	Vector2 size;
	size.x = abs(end.x - start.x);
	size.y = abs(end.y - start.y);
	start.x = start.x < end.x ? start.x : end.x;
	start.y = start.y < end.y ? start.y : end.y;
	
	Rectangle rect;
	rect.x = start.x;
	rect.y = start.y;
	rect.width = size.x;
	rect.height = size.y;
	DrawRectangleLinesEx(rect, 1.0f, SKYBLUE);
}

void rmn::GUI::OnDragCompleted(Vector2 start, Vector2 end)
{
	rmn::Vect2 in_game_start (start.x/tileWidth, start.y/tileWidth);
	rmn::Vect2 in_game_end (end.x/tileWidth, end.y/tileWidth);
	//std::cout << "drag detected between:" << in_game_start.x << '\t' << in_game_start.y 
	//	<< " & " << in_game_end.x << '\t' << in_game_end.y << '\n';
	
	rmn::Entity_manager::Instance()->Select_entities(in_game_start, in_game_end, Game_manager::Instance()->Get_local_player_ix());
}