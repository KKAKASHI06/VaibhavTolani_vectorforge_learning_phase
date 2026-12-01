#include "OperationLog.h"

OperationLog::OperationLog(string name) {
    fileName=name;
    logFile.open("fileName", ios::app);

    if (!logFile.is_open()) {
        cout << "Error opening log file!" << endl;
    }
}

OperationLog::~OperationLog() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

void OperationLog::logInsert(int id, vector<float> vec) {
    sequenceNumber++;

    logFile << sequenceNumber << " INSERT " << id << " " << vec.size();

    for (int i = 0; i < vec.size(); i++) {
        logFile << " " << vec[i];
    }

    logFile << endl;
    logFile.flush();

}

void OperationLog::logDelete(int id) {
    sequenceNumber++;

    logFile << sequenceNumber << " DELETE " << id << endl;
    logFile.flush();
}

void OperationLog::recover(VectorStore& store) {
    ifstream inputFile("fileName");

    if (!inputFile.is_open()) {
        cout << "Error opening log file for recovery!" << endl;
        return;
    }

    string line;

    while (getline(inputFile, line)) {
        stringstream ss(line);
        int seq, id;
        string operation;

        ss >> seq >> operation >> id;
        sequenceNumber = seq;

        if (operation == "INSERT") {
            int size;
            ss >> size;

            vector<float> vec(size);
            for (int i = 0; i < size; i++) {
                ss >> vec[i];
            }
            store.insert(id, vec);
        }

        else if (operation == "DELETE") {
            auto existing = store.getAll();

            if (existing.find(id) != existing.end()) {
                store.remove(id);
            }
        }
    }
    inputFile.close();
}