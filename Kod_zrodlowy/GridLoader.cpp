#include "GridLoader.h"
#include <fstream>
#include <cstdlib>

///
/// \brief przeksztalca wartosc string na int dla funkcji loadGridFromFile
/// \see loadGridFromFile(string filename, int &w, int &k, char floor, char wall)
int aquireNum(string line)
{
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
char** loadGridFromFile(const std::string &filename, int &w, int &k)
{
	std::cout << "attempting load...\n";
	string line;
	ifstream file(filename);
	if(!file.good())
	{
		std::cout << "PAPAJA!";
	}
	getline(file, line);//type
	
	getline(file, line);//W
	w = aquireNum(line);
	getline(file, line);//K
	k = aquireNum(line);
	getline(file, line);//title
	
	char** loaded_grid;
	//char** char_grid;
	loaded_grid = new char* [w];
	//char_grid = new char* [w];
    for(int i = 0; i < w; i++)
    {
    	loaded_grid[i] = new char[k];
    	//char_grid[i] = new char[k];
    }
	
	char current;
	for(int i = 0; i < w; i++)
	{
		getline(file, line);
		for(int j = 0; j < k; j++)//CAUTION!!! may require readjustment (j <= k)
		{
			current = line.at(j);
			loaded_grid[i][j] = current;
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
