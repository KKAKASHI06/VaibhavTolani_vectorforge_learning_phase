#pragma once
#include <bits/stdc++.h>
using namespace std;

class DistanceMetrics {
public:
    float euclidean(vector<float> a, vector<float> b);
    float cosine(vector<float> a, vector<float> b);
    float dotProduct(vector<float> a, vector<float> b);
};