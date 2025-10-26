#pragma once
#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct CS {
    int id;
    string name2;
    int number_workshop;
    int in_work;
    double effectiveness;
};

// Объявления функций для КС
void Add_cs(vector<CS>& cs_list);
void View_all_cs(const vector<CS>& cs_list);
void Edit_cs(vector<CS>& cs_list);
void Delete_cs(vector<CS>& cs_list);
void Search_cs(const vector<CS>& cs_list);