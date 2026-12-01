#pragma once
#include <bits/stdc++.h>
#include "VectorStore.h"
using namespace std;

class OperationLog {
private:
    int sequenceNumber = 0;
    ofstream logFile;
    string fileName;


public:
    OperationLog(string name="operations.log");
    ~OperationLog();

    // Prevents creating a new OperationLog object by copying an existing one.
    OperationLog(const OperationLog&) = delete;

    // Prevents assigning one existing OperationLog object to another.
    OperationLog& operator=(const OperationLog&) = delete;

    void logInsert(int id, vector<float> vec);
    void logDelete(int id);
    void recover(VectorStore& store);

};