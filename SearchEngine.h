#pragma once
#include "VectorStore.h"
#include "DistanceMetrics.h"
#include <bits/stdc++.h>
using namespace std;

class SearchEngine {
private:
    VectorStore& store;
    DistanceMetrics metrics;
    vector<pair<int, float>> visited;

public:
    SearchEngine(VectorStore& s);
    vector<pair<int, float>> search(vector<float> query, int k, string metric);
    vector<pair<int, float>> getVisited();
};