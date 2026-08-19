#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <chrono>
#include <cctype>
#include "graph.h"
using namespace std;

// Function to check if a string is a number (ID input)
bool isNumber(const string& s) {
    for (char c : s) {
        if (!isdigit(c)) return false;
    }
    return true;
}

int main() {
    // Load station names from stations.txt
    ifstream fin("stations.txt");
    if (!fin) {
        cerr << "Error: stations.txt file not found." << endl;
        return 1;
    }

    map<int, string> id2name;
    map<string, int> name2id;
    int id;
    string name;
    while (fin >> id >> name) {
        id2name[id] = name;
        name2id[name] = id;
    }
    fin.close();

    // Create graph with 50 stations (0..49)
    Graph metro(50);

    // Hardcoded connections between stations (bidirectional)
    // Format: metro.addEdge(u, v, weight);
    // (Weight represents travel time in minutes)
    metro.addEdge(0, 1, 2);
    metro.addEdge(1, 2, 1);
    metro.addEdge(2, 3, 5);
    metro.addEdge(3, 4, 4);
    metro.addEdge(3, 14, 1);
    metro.addEdge(4, 5, 4);
    metro.addEdge(4, 13, 10);
    metro.addEdge(4, 24, 7);
    metro.addEdge(4, 41, 10);
    metro.addEdge(4, 45, 1);
    metro.addEdge(5, 6, 3);
    metro.addEdge(5, 14, 2);
    metro.addEdge(5, 48, 1);
    metro.addEdge(6, 7, 2);
    metro.addEdge(7, 8, 9);
    metro.addEdge(7, 9, 3);
    metro.addEdge(8, 9, 2);
    metro.addEdge(9, 10, 10);
    metro.addEdge(9, 23, 8);
    metro.addEdge(10, 11, 3);
    metro.addEdge(10, 22, 6);
    metro.addEdge(10, 40, 9);
    metro.addEdge(11, 12, 7);
    metro.addEdge(11, 22, 5);
    metro.addEdge(12, 13, 3);
    metro.addEdge(12, 19, 4);
    metro.addEdge(13, 14, 6);
    metro.addEdge(13, 42, 5);
    metro.addEdge(14, 15, 2);
    metro.addEdge(15, 16, 8);
    metro.addEdge(15, 46, 3);
    metro.addEdge(16, 17, 4);
    metro.addEdge(17, 18, 1);
    metro.addEdge(17, 24, 8);
    metro.addEdge(18, 19, 5);
    metro.addEdge(18, 35, 10);
    metro.addEdge(19, 20, 3);
    metro.addEdge(20, 21, 9);
    metro.addEdge(21, 22, 2);
    metro.addEdge(22, 23, 4);
    metro.addEdge(23, 24, 1);
    metro.addEdge(23, 36, 4);
    metro.addEdge(23, 40, 3);
    metro.addEdge(24, 25, 6);
    metro.addEdge(25, 26, 7);
    metro.addEdge(25, 38, 2);
    metro.addEdge(26, 27, 5);
    metro.addEdge(27, 28, 1);
    metro.addEdge(28, 29, 6);
    metro.addEdge(29, 30, 4);
    metro.addEdge(30, 31, 2);
    metro.addEdge(31, 32, 7);
    metro.addEdge(32, 33, 3);
    metro.addEdge(33, 34, 8);
    metro.addEdge(34, 35, 6);
    metro.addEdge(35, 36, 2);
    metro.addEdge(35, 47, 9);
    metro.addEdge(36, 37, 2);
    metro.addEdge(37, 38, 7);
    metro.addEdge(38, 39, 2);
    metro.addEdge(39, 40, 6);
    metro.addEdge(40, 41, 6);
    metro.addEdge(40, 44, 9);
    metro.addEdge(41, 42, 10);
    metro.addEdge(42, 43, 5);
    metro.addEdge(43, 44, 1);
    metro.addEdge(44, 45, 8);
    metro.addEdge(45, 46, 9);
    metro.addEdge(46, 47, 2);
    metro.addEdge(47, 48, 7);
    metro.addEdge(48, 49, 2);
    // Example: built complete metro graph with some random connections above

    // Prompt user for source and destination
    string srcInput, destInput;
    cout << "Enter source station (ID or name): ";
    cin >> srcInput;
    cout << "Enter destination station (ID or name): ";
    cin >> destInput;

    // Parse source ID
    int src, dest;
    if (isNumber(srcInput)) {
        src = stoi(srcInput);
        if (id2name.find(src) == id2name.end()) {
            cerr << "Invalid station ID." << endl;
            return 1;
        }
    } else {
        if (name2id.find(srcInput) == name2id.end()) {
            cerr << "Invalid station name." << endl;
            return 1;
        }
        src = name2id[srcInput];
    }

    // Parse destination ID
    if (isNumber(destInput)) {
        dest = stoi(destInput);
        if (id2name.find(dest) == id2name.end()) {
            cerr << "Invalid station ID." << endl;
            return 1;
        }
    } else {
        if (name2id.find(destInput) == name2id.end()) {
            cerr << "Invalid station name." << endl;
            return 1;
        }
        dest = name2id[destInput];
    }

    // Choose algorithm
    cout << "Enter 'BFS' for unweighted shortest path or 'Dijkstra' for weighted shortest path: ";
    string mode;
    cin >> mode;

    vector<int> path;
    int totalCost = 0;

    // Measure execution time of the selected algorithm
    auto startTime = chrono::high_resolution_clock::now();

    if (mode == "BFS" || mode == "bfs") {
        path = metro.BFS(src, dest);
        // BFS result: number of stops is edges count = path length - 1
    } else if (mode == "Dijkstra" || mode == "dijkstra") {
        auto result = metro.Dijkstra(src, dest);
        path = result.first;
        totalCost = result.second;
        // totalCost is total travel time
    } else {
        cerr << "Unknown mode selection." << endl;
        return 1;
    }

    auto endTime = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();

    // Output results
    if (path.empty()) {
        cout << "No path found between source and destination." << endl;
    } else {
        cout << "\nShortest path: ";
        for (size_t i = 0; i < path.size(); ++i) {
            cout << id2name[path[i]];
            if (i != path.size() - 1) cout << " -> ";
        }
        cout << endl;

        if (mode == "BFS" || mode == "bfs") {
            cout << "Number of stops: " << (path.size() - 1) << endl;
        } else {
            cout << "Total travel time: " << totalCost << endl;
        }
        cout << "Execution time: " << duration << " ms" << endl;
    }

    return 0;
}
