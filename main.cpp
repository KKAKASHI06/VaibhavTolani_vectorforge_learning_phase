#include "SearchEngine.h"
#include "OperationLog.h"

int main(){

    VectorStore store;
    SearchEngine engine(store);

    OperationLog logger;

    string command;
    string line;
    while (getline(cin, line)) {
        stringstream ss(line);
        if (!(ss >> command)) {
            continue;
        }
        
        else  if (command == "QUIT") {
            break;
        }

        else if (command == "INSERT") {
            int id;
            ss >> id;

            vector<float> vec;
            float value;

            while (ss >> value) {
                vec.push_back(value);
            }

            auto existing = store.getAll();

            if (vec.empty()) {
                cout << "Empty vector!" << endl;
            }
            else if (!existing.empty() && vec.size() != existing.begin()->second.size()) {
                cout << "Dimension mismatch!" << endl;
            }
            else {
                logger.logInsert(id, vec);
                store.insert(id, vec);
            }
        }

        else if (command == "DELETE") {
            int id;
            ss >> id;
            logger.logDelete(id);
            store.remove(id);
        }

        else if (command == "SEARCH") {
            int k;
            string metric;

            ss >> k >> metric;

            vector<float> query;
            float value;

            while (ss >> value) {
                query.push_back(value);
            }

            vector<pair<int, float>> results = engine.search(query, k, metric);
            cout << "Top " << k << " results:\n";
            for (auto it : results) {
                cout << "ID: " << it.first << " Distance: " << it.second << endl;
            }

            vector<pair<int, float>> visited = engine.getVisited();

            cout << "\nVisited vectors:\n";
            for (auto it : visited) {
                cout << "ID: " << it.first
                    << " Distance: " << it.second << endl;
            }
        }

        else if (command == "RECOVER") {
            logger.recover(store);
        }

        else {
            cout << "Invalid command!" << endl;
        }
    }


    return 0;
}

