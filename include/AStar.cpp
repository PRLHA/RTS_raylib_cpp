#include "AStar.h"
#include <cmath>
#include <algorithm>
//ten skrypt wzialem gotowy i zmodyfikowalem do swoich potrzeb

rmn::AStar::AStar(int** terrain, int width, int height)
	: terrain(terrain), width(width), height(height) {}

rmn::AStar::AStar()
{}

void rmn::AStar::set_map(int** _terrain, int _width, int _height)
{
	terrain = _terrain;
	width = _width;
	height = _height;
}

std::queue<rmn::Vect2> rmn::AStar::FindClosestTraversablePositions(Vect2 start, int n, const std::vector<int>& traversable)
{
	std::queue<Vect2> closestPositions;
	std::queue<Vect2> openList;
	std::set<Vect2> visited;

	openList.push(start);
	visited.insert(start);

	traversableSet = std::unordered_set<int>(traversable.begin(), traversable.end());

	while (!openList.empty() && (int)closestPositions.size() < n) {
		Vect2 current = openList.front();
		openList.pop();

		if (IsTraversable(current)) {
			closestPositions.push(current);
		}

		for (Vect2 neighbor : GetNeighbors(current)) 
		{
			if (visited.find(neighbor) == visited.end()) {
				openList.push(neighbor);
				visited.insert(neighbor);
			}
		}
	}

	return closestPositions;
}

std::vector<rmn::Vect2> rmn::AStar::FindPath(rmn::Vect2 from, rmn::Vect2 to, const std::vector<int>& traversable) {
	traversableSet = std::unordered_set<int>(traversable.begin(), traversable.end());
	
	if(!IsTraversable(to))
	{
		return {};
	}
	
	auto compare = CompareNode();
	std::priority_queue<Node*, std::vector<Node*>, CompareNode> openList(compare);
	std::unordered_set<rmn::Vect2> closedList;

	Node* startNode = new Node(from, 0, H_cost_calc(from, to), nullptr);
	openList.push(startNode);

	while (!openList.empty()) {
		Node* currentNode = openList.top();
		openList.pop();

		if (currentNode->position == to) {
			std::vector<rmn::Vect2> path;
			while (currentNode != nullptr) {
				path.push_back(currentNode->position);
				currentNode = currentNode->parent;
			}
			std::reverse(path.begin(), path.end());
			return path;
		}

		closedList.insert(currentNode->position);

		for (rmn::Vect2 neighbor : GetNeighbors(currentNode->position)) {
			if (closedList.find(neighbor) != closedList.end() || !IsTraversable(neighbor)) {
				continue;
			}

			float gCost = currentNode->gCost + 1;
			if(currentNode->position.x != neighbor.x && currentNode->position.y != neighbor.y)
			{
				gCost = currentNode->gCost + 1.414f;
			}
			float hCost = H_cost_calc(neighbor, to);
			Node* neighborNode = new Node(neighbor, gCost, hCost, currentNode);

			openList.push(neighborNode);
		}
	}

	return {};
}

std::vector<rmn::Vect2> rmn::AStar::GetNeighbors(rmn::Vect2 position) {
	std::vector<rmn::Vect2> neighbors;

	std::vector<rmn::Vect2> directions = {
		rmn::Vect2(1, 0), rmn::Vect2(-1, 0), rmn::Vect2(0, 1), rmn::Vect2(0, -1),
		rmn::Vect2(1, 1), rmn::Vect2(-1, -1), rmn::Vect2(-1, 1), rmn::Vect2(1, -1)
	};

	for (rmn::Vect2 dir : directions) {
		rmn::Vect2 neighborPos = position + dir;
		if (neighborPos.x >= 0 && neighborPos.x < width && neighborPos.y >= 0 && neighborPos.y < height) {
			neighbors.push_back(neighborPos);
		}
	}

	return neighbors;
}

bool rmn::AStar::IsTraversable(rmn::Vect2 position) {
	return traversableSet.find(terrain[(int)(position.y+0.5f)][(int)(position.x+0.5f)]) != traversableSet.end();
}

float rmn::AStar::H_cost_calc(rmn::Vect2 a, rmn::Vect2 b)
{
	return std::max(std::abs(a.x - b.x), std::abs(a.y - b.y));
	//max, bo mamy 8 kierunkowy
}

bool rmn::AStar::IsPosTraversable(Vect2 position, const std::vector<int>& traversable)
{
	traversableSet = std::unordered_set<int>(traversable.begin(), traversable.end());
	return IsTraversable(position);
}