#include "VectorStore.h"

void VectorStore::insert(int id, vector<float> vec) {

    if (vec.empty()) {
        cout << "Error: Empty vector!" << endl;
        return;
    }

    if (dimension == -1) {
        dimension = vec.size();
    }
    else if (vec.size() != dimension) {
        cout << "Error: Dimension mismatch!" << endl;
        return;
    }

    data[id] = vec;
}

void VectorStore::remove(int id) {

    if (data.find(id) != data.end()) {
        data.erase(id);
    }
    else {
        cout << "Given ID does not exist" << endl;
    }

}

unordered_map<int, vector<float>> VectorStore::getAll() {
    return data;
}