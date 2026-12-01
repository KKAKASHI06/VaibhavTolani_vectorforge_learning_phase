OOPS Assignment
===============

A basic vector search engine built using C++ and Object-Oriented Programming.

FEATURES
--------

- Insert, update and delete vectors using unique IDs.
- Search for the Top-K closest vectors.
- Supports Euclidean, Cosine and Dot Product distance metrics.
- Tracks visited vectors and their distances.
- Saves operations in a log file.
- Recovers data from the log file.

BUILD AND RUN THE CLI
---------------------

Compile (Windows / macOS / Linux):

g++ main.cpp VectorStore.cpp DistanceMetrics.cpp SearchEngine.cpp OperationLog.cpp -o main

Run:

Windows:       .\main

macOS/Linux:   ./main


COMMANDS
--------

INSERT <id> <values...>
DELETE <id>
SEARCH <k> <metric> <query values...>
RECOVER
QUIT

Supported metrics: euclidean, cosine, dot.


AUTOMATED TESTS
---------------

The project includes tests.cpp, which tests:

1. Distance metric calculations.
2. Top-3 and Top-5 search across 25 vectors.
3. Updating and deleting vectors.
4. Edge cases.
5. Crash recovery.

Compile:

g++ tests.cpp VectorStore.cpp DistanceMetrics.cpp SearchEngine.cpp OperationLog.cpp -o tests

Run:

Windows:       .\tests

macOS/Linux:   ./tests
