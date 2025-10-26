#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include "Pipe.h"
#include "CS.h"

using namespace std;

// Объявления функций меню
int menu();
void View_all_objects(const vector<Pipe>& pipes, const vector<CS>& cs_list);
void Save(const vector<Pipe>& pipes, const vector<CS>& cs_list);
void Load(vector<Pipe>& pipes, vector<CS>& cs_list, int& nextPipeId, int& nextCSId);