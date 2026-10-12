#pragma once
#include "Vect2.h"
//#include "astar/Navigate.h" Nah fam, it ain't gonna work.
#include "AStar.h"
#include "GridLoader.h"
#include <vector>
#include <queue>

#include <iostream> //debug only

namespace rmn
{

///\brief wraper klasy AStar
class Navigation_manager
{
	static Navigation_manager* ms_instance;

private:
	Navigation_manager(const Navigation_manager&) = delete;
	Navigation_manager& operator=(const Navigation_manager&) = delete;
	Navigation_manager(Navigation_manager&&) = delete;
	Navigation_manager& operator=(Navigation_manager&&) = delete;
	
	int** map;
	int agentSize = 1;
	bool mapLoaded = false;
	int w, k;
	AStar navig8; ///< instancja AStar

public:
	int** get_map(int &_w, int &_k);
	static Navigation_manager* Instance();
	static void Release();
	
	void set_up_navigation();
	void load_file();
	///\brieg zwraca sciezke od do
	std::vector<Vect2> get_path(Vect2 from, Vect2 to);
	///\brieg zwraca n pozycji bliskich start i przejezdnych
	std::queue<Vect2> get_closest_positions(Vect2 start, int n);
	bool get_is_traversable(Vect2 pos);
	//void 
	
	void print_map();

private:
	Navigation_manager();
	~Navigation_manager();
	
	int aquireNum(string line);
	int** loadGridFromFile(const std::string &filename, int &w, int &k);
};

}
