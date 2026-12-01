#include <bits/stdc++.h>
#include "VectorStore.h"
#include "DistanceMetrics.h"
#include "SearchEngine.h"
#include "OperationLog.h"

using namespace std;


// Helper function to compare floating-point numbers
bool closeEnough(float a, float b) {
    return fabs(a - b) < 0.0001;
}


// TEST 1: Distance Metrics

void testDistanceMetrics() {
    DistanceMetrics metrics;

    vector<float> a = {1, 2};
    vector<float> b = {4, 6};

    assert(closeEnough(metrics.euclidean(a, b), 5));

    vector<float> c = {1, 0};
    vector<float> d = {0, 1};

    assert(closeEnough(metrics.cosine(c, d), 1));

    vector<float> e = {1, 2};
    vector<float> f = {3, 4};

    assert(closeEnough(metrics.dotProduct(e, f), -11));

    cout << "Test 1 passed: Distance metrics\n";
}


// TEST 2: Top-K Search Across 25 Vectors

void testTopK() {
    VectorStore store;
    SearchEngine engine(store);

    for (int i = 1; i <= 25; i++) {
        store.insert(i, {(float)i});
    }

    vector<float> query = {0};

    // Top 3
    auto top3 = engine.search(query, 3, "euclidean");

    assert(top3.size() == 3);

    for (int i = 0; i < 3; i++) {
        assert(top3[i].first == i + 1);
    }

    // Top 5
    auto top5 = engine.search(query, 5, "euclidean");

    assert(top5.size() == 5);

    for (int i = 0; i < 5; i++) {
        assert(top5[i].first == i + 1);
    }

    cout << "Test 2 passed: Top-K search\n";
}


// TEST 3: Updating and Deleting Vectors

void testUpdateDelete() {
    VectorStore store;
    SearchEngine engine(store);

    store.insert(1, {1, 0});
    store.insert(2, {2, 0});

    // Update ID 1
    store.insert(1, {10, 0});

    vector<float> query = {0, 0};

    auto results = engine.search(query, 2, "euclidean");

    assert(results[0].first == 2);
    assert(results[1].first == 1);

    // Delete ID 2
    store.remove(2);

    results = engine.search(query, 5, "euclidean");

    assert(results.size() == 1);
    assert(results[0].first == 1);

    cout << "Test 3 passed: Update and delete\n";
}


// TEST 4: Edge Cases

void testEdgeCases() {

    // Searching an empty store
    {
        VectorStore store;
        SearchEngine engine(store);

        auto results = engine.search({1, 2}, 3, "euclidean");

        assert(results.empty());
    }

    // k = 0 and k larger than stored vectors
    {
        VectorStore store;
        SearchEngine engine(store);

        store.insert(1, {1, 2});
        store.insert(2, {3, 4});

        auto zeroResults = engine.search({0, 0}, 0, "euclidean");
        assert(zeroResults.empty());

        auto largeResults = engine.search({0, 0}, 10, "euclidean");
        assert(largeResults.size() == 2);
    }

    // Empty vector and dimension mismatch
    {
        VectorStore store;

        store.insert(1, {1, 2});
        store.insert(2, {});
        store.insert(3, {1, 2, 3});

        auto data = store.getAll();

        assert(data.size() == 1);
        assert(data.find(1) != data.end());
    }

    // Mismatched query dimensions
    {
        VectorStore store;
        SearchEngine engine(store);

        store.insert(1, {1, 2});

        auto results = engine.search({1, 2, 3}, 1, "euclidean");

        assert(results.empty());
    }

    // Deleting a nonexistent ID
    {
        VectorStore store;

        store.insert(1, {1, 2});
        store.remove(999);

        auto data = store.getAll();

        assert(data.size() == 1);
    }

    cout << "Test 4 passed: Edge cases\n";
}


// TEST 5: Crash Recovery

void testRecovery() {

    // Remove the old test log, if it exists
    std::remove("test_operations.log");

    vector<pair<int, float>> beforeRecovery;

    // First engine
    {
        VectorStore store;
        SearchEngine engine(store);
        OperationLog logger("test_operations.log");

        // Insert 5 vectors
        for (int i = 1; i <= 5; i++) {
            vector<float> vec = {(float)i, 0};

            logger.logInsert(i, vec);
            store.insert(i, vec);
        }

        // Delete 2 vectors
        logger.logDelete(2);
        store.remove(2);

        logger.logDelete(4);
        store.remove(4);

        // Save search results
        beforeRecovery = engine.search({0, 0}, 5, "euclidean");
    }

    // First engine and logger are destroyed here.

    // Create a new engine and recover
    {
        VectorStore newStore;
        SearchEngine newEngine(newStore);
        OperationLog newLogger("test_operations.log");

        newLogger.recover(newStore);

        auto afterRecovery =
            newEngine.search({0, 0}, 5, "euclidean");

        assert(beforeRecovery.size() == afterRecovery.size());

        for (int i = 0; i < beforeRecovery.size(); i++) {

            assert(beforeRecovery[i].first == afterRecovery[i].first);

            assert(closeEnough(
                beforeRecovery[i].second,
                afterRecovery[i].second
            ));
        }
    }

    cout << "Test 5 passed: Crash recovery\n";
}


// MAIN

int main() {

    cout << "\nRunning automated tests...\n\n";

    testDistanceMetrics();
    testTopK();
    testUpdateDelete();
    testEdgeCases();
    testRecovery();

    cout << "\nAll tests passed successfully!\n";

    return 0;
}