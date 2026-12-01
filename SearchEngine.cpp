#include "SearchEngine.h"
SearchEngine::SearchEngine(VectorStore& s) : store(s) {}

bool compare(pair<int, float> a, pair<int, float> b) {
    return a.second < b.second;
}

vector<pair<int, float>> SearchEngine::search(vector<float> query, int k, string metric) {
    visited.clear();

    unordered_map<int, vector<float>> storedVectors = store.getAll();

    vector<pair<int, float>> results;
    for (auto it : storedVectors) {
        float score;

        if (metric == "euclidean") {
            score = metrics.euclidean(query, it.second);
        }
        else if (metric == "cosine") {
            score = metrics.cosine(query, it.second);
        }
        else if (metric == "dot") {
            score = metrics.dotProduct(query, it.second);
        }
        else {
            cout << "Enter a valid metric!" << endl;
            return {};
        }

        if (score == -1) {
            continue;
        }
        results.push_back({it.first, score});
        visited.push_back({it.first, score});
    }

    sort(results.begin(), results.end(), compare);

    vector<pair<int, float>> topK;
    for (int i = 0; i < k && i < results.size(); i++) {
        topK.push_back(results[i]);
    }

    return topK;   
}

vector<pair<int, float>> SearchEngine::getVisited() {
    return visited;
}