#include "Game_manager.h"

rmn::Game_manager* rmn::Game_manager::ms_instance{ nullptr };

rmn::Game_manager::Game_manager()
{
	gme_commands = {{
		{"help", [this]() {
			std::cout << "there are " << gme_commands.size() << " commands:\n";
			for(int i = 1; i < (int)gme_commands.size(); i++)
			{
				std::cout << '\t' << gme_commands[i].name << '\n';
			}
			return;
		}},
		{"more_funds", [this]() { Award_funds_to_player(10000); }},
		{"list_id", [this]() { List_player_IDs(); }},
		{"set_building", [this]()
		{
			std::string cmd_param1;
			std::cout << SCT_manager::Instance()->get_unit_names();
			std::cout << "name it, we'll build it!\n";
			std::cin >> cmd_param1;
			GUI::Instance()->desired_building_type = cmd_param1;
		}},
		{"get_tech", [this]()
		{
			std::string cmd_param1;
			std::cout << "name tech to get\n";
			std::cin >> cmd_param1;
			if(get_local_player_technology(cmd_param1))
			{
				std::cout << "tech available!\n";
			}
			else
			{
				std::cout << "tech NOT available!\n";
			}
		}}
	}};
	/*if(command_name == "list_id")
	{
		List_player_IDs();
	}
	else if(command_name == "set_building")
	{
		std::string cmd_param1;
		std::cout << SCT_manager::Instance()->get_unit_names();
		std::cout << "name it, we'll build it!\n";
		std::cin >> cmd_param1;
		GUI::Instance()->desired_building_type = cmd_param1;
	}*/
}

rmn::Game_manager::~Game_manager()
{
}

rmn::Game_manager* rmn::Game_manager::Instance()
{
	if (ms_instance == nullptr) {
		ms_instance = new rmn::Game_manager{};
	}
	return ms_instance;
}

void rmn::Game_manager::Release()
{
	delete ms_instance;
	ms_instance = nullptr;
}

void rmn::Game_manager::Start_game()
{
	last_time = std::chrono::steady_clock::now();
}

void rmn::Game_manager::Listen_for_command()
{
	std::cout << "input command (\"help\" for list)\n";
	std::string command_name;
	std::cin >> command_name;
	for (const game_command& cmd : gme_commands) 
	{
		if (cmd.name == command_name) 
		{
			cmd.action();
			return;
		}
	}
	std::cout << "Command not found: " << command_name << '\n';
}

void rmn::Game_manager::List_player_IDs()
{
	std::cout << "listing ids\n";
	for(auto plr : players)
	{
		std::cout << plr.getId() << '\n';
	}
}

int rmn::Game_manager::Get_local_player_funds()
{
	return players[local_player_ix].getFunds();
}

void rmn::Game_manager::Create_local_player()
{
	local_player_ix = players.size();
	Player new_player(true, local_player_ix); // tu jest blad, jesli gracz zostanie usuniety, moze zwolnic sie id
	players.push_back(new_player);
}

void rmn::Game_manager::Create_computer_player()
{
	Player new_player(true, players.size()); // tu jest blad, jesli gracz zostanie usuniety, moze zwolnic sie id
	players.push_back(new_player);
}

void rmn::Game_manager::Create_local_player(int R, int G, int B)
{
	
}

void rmn::Game_manager::Create_computer_player(int R, int G, int B)
{
	
}

void rmn::Game_manager::Award_funds_to_player(int amt, int ix)
{
	if(ix == -1)
	{
		ix = local_player_ix;
	}
	if(ix >= (int)players.size() || ix < 0)
	{
		std::cout << "Game manager err: Award funds ix out of bounds\n";
		return;
	}
	players[ix].addFunds(amt);
}

bool rmn::Game_manager::Check_and_pay_any_player(int cost, int ix)
{
	if(ix == -1)
	{
		ix = local_player_ix;
	}
	if(ix >= (int)players.size() || ix < 0)
	{
		std::cout << "Game manager err: Check_and_pay_any_player ix out of bounds\n";
		return false;
	}
	return players[ix].CheckAndPayCost(cost);
}

bool rmn::Game_manager::get_any_player_technology(std::string tech_name, std::weak_ptr<Entity>& currentPrimarty, int ix)
{
	std::cout << ix << " ix\n";
	if(ix == -1)
	{
		ix = local_player_ix;
	}
	if(ix >= (int)players.size() || ix < 0)
	{
		std::cout << "Game manager err: Check_and_pay_any_player ix out of bounds\n";
		return false;
	}
	return players[ix].get_technology(tech_name, currentPrimarty);
}

bool rmn::Game_manager::get_any_player_technology(std::string tech_name, int ix)
{
	if(ix == -1)
	{
		ix = local_player_ix;
	}
	if(ix >= (int)players.size() || ix < 0)
	{
		std::cout << "Game manager err: Check_and_pay_any_player ix out of bounds\n";
		return false;
	}
	return players[ix].get_technology(tech_name);
}

void rmn::Game_manager::set_any_player_technology(std::weak_ptr<Entity>& newPrimary, int ix)
{
	if(ix == -1)
	{
		ix = local_player_ix;
	}
	if(ix >= (int)players.size() || ix < 0)
	{
		std::cout << "Game manager err: Check_and_pay_any_player ix out of bounds\n";
		return;
	}
	players[ix].set_technology(newPrimary);
}

bool rmn::Game_manager::get_local_player_technology(std::string tech_name, std::weak_ptr<Entity>& currentPrimarty)
{
	return players[local_player_ix].get_technology(tech_name, currentPrimarty);
}

bool rmn::Game_manager::get_local_player_technology(std::string tech_name)
{
	return players[local_player_ix].get_technology(tech_name);
}

void rmn::Game_manager::set_local_player_technology(std::weak_ptr<Entity>& newPrimary)
{
	players[local_player_ix].set_technology(newPrimary);
}

void rmn::Game_manager::set_player_color(int R, int G, int B, int ix)
{
	if(ix == -1)
	{
		ix = local_player_ix;
	}
	if(ix >= (int)players.size() || ix < 0)
	{
		std::cout << "Game manager err: Check_and_pay_any_player ix out of bounds\n";
		return;
	}
	players[ix].set_color(R, G, B);
}

void rmn::Game_manager::get_player_color(int& R, int& G, int& B, int ix)
{
	if(ix == -1)
	{
		ix = local_player_ix;
	}
	if(ix >= (int)players.size() || ix < 0)
	{
		std::cout << "Game manager err: Check_and_pay_any_player ix out of bounds\n";
		return;
	}
	players[ix].get_color(R, G, B);
}

float rmn::Game_manager::delta_time()
{
	auto current_time = std::chrono::steady_clock::now();
	std::chrono::duration<float, std::milli> delta = current_time - last_time;
	last_time = current_time;
	return delta.count()/1000;
}

int rmn::Game_manager::get_victor()
{
	float dt = delta_time();
	if(end_of_game)
	{
		//std::cout << final_count_down << '\n';
		final_count_down -= dt;
		if(final_count_down < 0)
		{
			return victor;
		}
		else
		{
			return -2;
		}
	}
	//std::cout << time_till_eog_check << '\n';
	
	time_till_eog_check -= dt;
	if(time_till_eog_check < 0)
	{
		for(int i = 0; i < players.size(); i++)
		{
			if(!get_any_player_technology("constructor", i))
			{
				std::cout << "player " << i << "CONSTRUCTOR LOST\n";
				std::cout << "Battle control - terminated\n";
				victor = i;
				end_of_game = true;
				break;
			}
		}
		time_till_eog_check = 1.0f;
	}
	
	return -1;
}