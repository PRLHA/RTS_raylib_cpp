#pragma once
#include "Building.h"
#include <memory>
#include <unordered_map>
namespace rmn
{

class Player
{
public:
	//static Player* LocalPlayerInstance;//This needs to change Game manager should remember local player
	Player();
	Player(bool _is_local);
	Player(bool _is_local, int _id);
	~Player();
	void addFunds(int funds_added);
	void setFunds(int new_funds);
	
	///\brief sprawdza czy gracz ma fundusze i odejmuje je, jesli ma
	bool CheckAndPayCost(int cost);
	int getFunds();
	int getId();
	
	
	///\brief sprawdza czy gracz ma dana technologie i zwraca przez referencje wskaznik na nia
	bool get_technology(std::string tech_name, std::weak_ptr<Entity>& currentPrimarty);
	///\brief sprawdza czy gracz ma dana technologie
	bool get_technology(std::string tech_name);
	///\brief daje graczowi technologie
	void set_technology(std::weak_ptr<Entity>& newPrimary);
	void set_color(int R, int G, int B)
	{
		clrRed = R;
		clrGreen = G;
		clrBlue = B;
	}
	
	void get_color(int& R, int& G, int& B)
	{
		R = clrRed;
		G = clrGreen;
		B = clrBlue;
	}
private:
	static int amt_of_players;
	int player_id;
	int funds;
	bool is_local_player;
	
	int clrRed = 255;
	int clrGreen = 255;
	int clrBlue = 255;
	std::unordered_map<std::string, std::weak_ptr<Entity>> technology;
};

}

