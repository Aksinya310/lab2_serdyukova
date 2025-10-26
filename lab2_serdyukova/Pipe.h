#pragma once
#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Pipe {
    int id;
    string name1;
    double length;
    double diameter;
    bool sign;
};

// Объявления функций для труб
void Add_pipe(vector<Pipe>& pipes);
void View_all_pipes(const vector<Pipe>& pipes);
void Edit_pipe(vector<Pipe>& pipes);
void Delete_pipe(vector<Pipe>& pipes);
void Search_pipes(const vector<Pipe>& pipes);
void Batch_edit_pipes(vector<Pipe>& pipes);