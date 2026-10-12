#pragma once
#include <vector>
#include <iostream>
#include <array>
#include <chrono>
#include "GUI.h"
#include "Entity_manager.h"
#include "SCT_manager.h"
#include "Building.h"
#include "Player.h"

namespace rmn
{
	
/// \brief de facto wraper dla Player
class Game_manager
{
	static Game_manager* ms_instance;

private:
	Game_manager(const Game_manager&) = delete;
	Game_manager& operator=(const Game_manager&) = delete;
	Game_manager(Game_manager&&) = delete;
	Game_manager& operator=(Game_manager&&) = delete;
	
	std::vector<Player> players; ///< lista graczy
	int local_player_ix = -1; ///< indeks lokalnego gracza (tak chcialem usieciowic ten projekt)
	
	struct game_command {
		std::string name;
		std::function<void()> action;
	};
	std::array<game_command, 5> gme_commands; ///< lista komend uzywanych z linii komend
	
	std::chrono::steady_clock::time_point last_time;
	float delta_time();
	float time_till_eog_check = 2.0f;
	float final_count_down = 6.0f;
	int victor = -1;
	bool end_of_game = false;
public:
	static Game_manager* Instance();
	static void Release();
	
	///\brief zaczyna nasluchiwac komend z wejscia standardowego
	void Listen_for_command();
	void List_player_IDs();
	void List_commands();
	
	///\brief tworzy gracza i zapisuje jego ix
	void Create_local_player();
	void Create_computer_player();
	void Create_local_player(int R, int G, int B);
	void Create_computer_player(int R, int G, int B);
	void Award_funds_to_player(int amt, int ix = -1);
	void Get_any_player_funds(int ix);//not yet implemented
	int Get_local_player_funds();
	bool Check_and_pay_any_player(int cost, int ix = -1);
	
	void Start_game();
	
	int get_victor();
	
	int Get_local_player_ix()
	{
		return local_player_ix;
	}
	
	///\brief sprawdza czy gracz ma dana technologie i zwraca przez referencje wskaznik na nia
	bool get_any_player_technology(std::string tech_name, std::weak_ptr<Entity>& currentPrimarty, int ix = -1);
	///\brief sprawdza czy gracz ma dana technologie
	bool get_any_player_technology(std::string tech_name, int ix = -1);
	///\brief daje graczowi technologie
	void set_any_player_technology(std::weak_ptr<Entity>& newPrimary, int ix = -1);
	
	///\brief sprawdza czy gracz lokalny ma dana technologie i zwraca przez referencje wskaznik na nia
	bool get_local_player_technology(std::string tech_name, std::weak_ptr<Entity>& currentPrimarty);
	///\brief sprawdza czy gracz lokalny ma dana technologie
	bool get_local_player_technology(std::string tech_name);
	///\brief daje graczowi lokalnemu technologie
	void set_local_player_technology(std::weak_ptr<Entity>& newPrimary);
	
	void set_player_color(int R, int G, int B, int ix = -1);
	void get_player_color(int& R, int& G, int& B, int ix = -1);

private:
	Game_manager();
	~Game_manager();

};

}

