#include "Player.h"

rmn::Player::Player()
{
	funds = 0;
	is_local_player = false;
	//amt_of_players = amt_of_players + 1;
}

#include <iostream>
//rmn::Player* rmn::Player::LocalPlayerInstance = nullptr;

rmn::Player::Player(bool _is_local, int _id)
{
	funds = 0;
	is_local_player = _is_local;
	player_id = _id;
	/*if(LocalPlayerInstance == nullptr)
	{
		LocalPlayerInstance = this;
	}
	else
	{
		std::cerr << "ERR: Player multiple local instances!\n";
	}*/
	
	//Player::amt_of_players++;
}

rmn::Player::~Player()
{
	//Player::amt_of_players--;
}

void rmn::Player::addFunds(int funds_added)
{
	funds += funds_added;
}

void rmn::Player::setFunds(int new_funds)
{
	funds = new_funds;
}

bool rmn::Player::CheckAndPayCost(int cost)
{
	if(cost > funds)
	{
		return false;
	}
	funds -= cost;
	return true;
}

int rmn::Player::getFunds()
{
	return funds;
}

int rmn::Player::getId()
{
	return player_id;
}

bool rmn::Player::get_technology(std::string tech_name)
{
	//std::cout << tech_name << " getting tech\n";
	if(tech_name == "")//this is only for debug
	{
		return true;
	}
	if(technology.find(tech_name) == technology.end())
	{
		return false;
	}
	if(technology[tech_name].expired())
	{
		technology.erase(tech_name);
		return false;
	}
	return true;
}

bool rmn::Player::get_technology(std::string tech_name, std::weak_ptr<Entity>& currentPrimarty)
{
	if(tech_name == "")//this is only for debug
	{
		return true;
	}
	if(technology.find(tech_name) == technology.end())
	{
		return false;
	}
	if(technology[tech_name].expired())
	{
		technology.erase(tech_name);
		return false;
	}
	currentPrimarty = technology[tech_name];
	return true;
}

void rmn::Player::set_technology(std::weak_ptr<rmn::Entity>& newPrimary)
{
	technology[newPrimary.lock()->name] = newPrimary;
}