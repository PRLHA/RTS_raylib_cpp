#ifndef GRIDLOADER_H
#define GRIDLOADER_H
#include <iostream>
using namespace std;

int aquireNum(string line);

///\brief laduje mape z pliku
char** loadGridFromFile(string filename, int &w, int &k);

#endif
