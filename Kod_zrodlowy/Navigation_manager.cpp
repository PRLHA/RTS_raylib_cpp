#include "Navigation_manager.h"
#include "GridLoader.h"
#include <string>
#include <fstream>
#include <math.h>

rmn::Navigation_manager* rmn::Navigation_manager::ms_instance{ nullptr };

rmn::Navigation_manager::Navigation_manager()
{
	set_up_navigation();
}

rmn::Navigation_manager::~Navigation_manager()
{
}

rmn::Navigation_manager* rmn::Navigation_manager::Instance()
{
	if (ms_instance == nullptr) { //nullptr
		ms_instance = new rmn::Navigation_manager{};
	}
	return ms_instance;
}

void rmn::Navigation_manager::Release()
{
	delete ms_instance;
	ms_instance = nullptr; //nullptr;
}

std::vector<rmn::Vect2> rmn::Navigation_manager::get_path(Vect2 from, Vect2 to)
{
	from.x = (int)round(from.x);
	from.y = (int)round(from.y);
	return navig8.FindPath(from, to, {'.'});
}

std::queue<rmn::Vect2> rmn::Navigation_manager::get_closest_positions(Vect2 start, int n)
{
	return navig8.FindClosestTraversablePositions(start, n, {'.'});
}

bool rmn::Navigation_manager::get_is_traversable(Vect2 pos)
{
	return navig8.IsPosTraversable(pos, {'.'});
}

void rmn::Navigation_manager::set_up_navigation()
{
	load_file();
	navig8.set_map(map, k, w);
}

void rmn::Navigation_manager::load_file()
{
	std::string adress = "assets/data/map.map";
	map = loadGridFromFile(adress, w, k);
}

void rmn::Navigation_manager::print_map()
{
	for(int i = 0; i < w; i++)
	{
		for(int j = 0; j < k; j++)
		{
			std::cout << (char)map[i][j];
		}
		cout << '\n';
	}
}

int rmn::Navigation_manager::aquireNum(string line)
{
	std::cout << "converting a num\n";
	while(line.length() > 0)
	{
		if(line.at(0) >= '0' && line.at(0) <= '9')
		{
			break;
		}
		else
		{
			line.erase(0, 1);
		}
	}
	
	int num;
	num = atoi(line.c_str());
	return num;
}


/// \brief otwiera plik z mapa i ekstraktuje z niego dane potrzebne innym funkcjom
/// \param filename  sciezka do pliku
/// \param w zmienna do ktorej zostanie zapisana ilosc wierszy
/// \param k zmienna do ktorej zostanie zapisana ilosc kolumn
/// \return dwuwymiarowa dynamiczna tablica int zawierajaca mape przeszkod
int** rmn::Navigation_manager::loadGridFromFile(const std::string &filename, int &w, int &k)
{
	std::cout << "attempting load...\n";
	std::cout << "line ";
	std::string line;
	std::cout << "ifstreaming...  ";
	std::ifstream file;
	file.open(filename);
	std::cout << "done!\n";
	if(!file.good())
	{
		std::cout << "PAPAJA!\n";
	}
	getline(file, line);//type
	
	getline(file, line);//W
	w = aquireNum(line);
	getline(file, line);//K
	k = aquireNum(line);
	getline(file, line);//title
	
	int** loaded_grid;
	//char** char_grid;
	loaded_grid = new int* [w];
	//char_grid = new char* [w];
    for(int i = 0; i < w; i++)
    {
    	loaded_grid[i] = new int[k];
    	//char_grid[i] = new char[k];
    }
	
	char current;
	for(int i = 0; i < w; i++)
	{
		getline(file, line);
		for(int j = 0; j < k; j++)//CAUTION!!! may require readjustment (j <= k)
		{
			current = line.at(j);
			loaded_grid[i][j] = (int)current;
			/*if(current == wall)
			{
				loaded_grid[i][j] = -2;
			}
			else
			{
				loaded_grid[i][j] = -1;
			}*/
		}
	}
	
	file.close();
	return loaded_grid;
}

int** rmn::Navigation_manager::get_map(int &_w, int &_k)
{
	_w = w;
	_k = k;
	return map;
}