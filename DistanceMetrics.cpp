#include "DistanceMetrics.h"

float DistanceMetrics::euclidean(vector<float> a, vector<float> b) {
    if (a.size() != b.size()) {
        cout << "Dimension mismatch!" << endl;
        return -1;
    }

    float sum = 0;

    for (int i = 0; i < a.size(); i++) {
        sum += (a[i] - b[i]) * (a[i] - b[i]);
    }

    return sqrt(sum);
}


float DistanceMetrics::cosine(vector<float> a, vector<float> b) {
    if (a.size() != b.size()) {
        cout << "Dimension mismatch!" << endl;
        return -1;
    }

    float dot = 0, magA = 0, magB = 0;

    for (int i = 0; i < a.size(); i++) {
        dot += a[i] * b[i];
        magA += a[i] * a[i];
        magB += b[i] * b[i];
    }

    if (magA == 0 || magB == 0) {
        cout << "Cosine distance undefined for zero vectors!" << endl;
        return -1;
    }

    return 1 - (dot / (sqrt(magA) * sqrt(magB)));
}


float DistanceMetrics::dotProduct(vector<float> a, vector<float> b) {
    if (a.size() != b.size()) {
        cout << "Dimension mismatch!" << endl;
        return -1;
    }

    float dot = 0;

    for (int i = 0; i < a.size(); i++) {
        dot += a[i] * b[i];
    }

    return -dot;
}