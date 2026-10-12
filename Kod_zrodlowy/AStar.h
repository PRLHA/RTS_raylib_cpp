#pragma once
#include "Vect2.h"
#include <vector>
#include <queue>
#include <set>
#include <unordered_set>


namespace rmn
{

/// \brief Ta klasa zawiera algorytm astar
class AStar {
private:
	int** terrain;
	int width;
	int height;
	std::unordered_set<int> traversableSet;

	struct Node {
		Vect2 position;
		float gCost;
		float hCost;
		float fCost;
		Node* parent;

		Node(Vect2 pos, float g, float h, Node* par)
			: position(pos), gCost(g), hCost(h), fCost(g + h), parent(par) {}
	};

	struct CompareNode {
		bool operator()(Node* a, Node* b) {
			return a->fCost > b->fCost;
		}
	};


	std::vector<Vect2> GetNeighbors(Vect2 position);
	bool IsTraversable(Vect2 position);
	float H_cost_calc(Vect2 a, Vect2 b);
public:
	AStar(int** terrain, int width, int height);
	AStar();
	
	/// \brief ustawia mape na ktorej rozgrywa sie gra
	/// \param _terrain 2d tablica int, bedaca reprezentacja tekstowa/liczbowa swiata gry
	/// \param _width szerokosc mapy
	/// \param _height wyskosc mapy
	void set_map(int** _terrain, int _width, int _height);
	const int** get_map(int &w, int &h);

	/// \brief pobiera sciezke od jednej do drogiej pozycji
	/// \param from pozycja startowa
	/// \param to pozycja koncowa
	/// \param traversable zbior pol po ktorych mozna sie poruszac
	/// \return wektor pozycji tworzacych scierzke
	std::vector<Vect2> FindPath(Vect2 from, Vect2 to, const std::vector<int>& traversable);
	
	/// \brief pobiera kolejke bliskich siebie pozycji
	/// \param start srodek zbioru pozycji
	/// \param n ile pozycji pobrac
	/// \param traversable zbior pol po ktorych mozna sie poruszac
	/// \return kolejka ze zbiorem pozycji
	std::queue<Vect2> FindClosestTraversablePositions(Vect2 start, int n, const std::vector<int>& traversable);
	
	/// \brief czy mozna przejechac po tym
	/// \param position pozycja node'a
	/// \param traversable zbior pol po ktorych mozna sie poruszac
	bool IsPosTraversable(Vect2 position, const std::vector<int>& traversable);
};
}