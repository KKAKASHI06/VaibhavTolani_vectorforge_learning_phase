#pragma once
#include <bits/stdc++.h>
using namespace std;

class VectorStore {
private:
    unordered_map<int, vector<float>> data;
    int dimension = -1;

public:
    unordered_map<int, vector<float>> getAll();
    void insert(int id, vector<float> vec);
    void remove(int id);
};