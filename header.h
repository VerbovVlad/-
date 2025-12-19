#ifndef HEADER_H
#define HEADER_H

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>

class DisjointSet {
private:
    std::vector<int> parent;

public:
    DisjointSet(int n);
    int find(int u);
    void unionSets(int u, int v);
};

class Graph {
private:
    int V;
    std::vector<std::pair<int, std::pair<int, int>>> edges;
    std::vector<std::pair<int, std::pair<int, int>>> mst;

public:
    Graph();
    void addEdge(int u, int v, int weight);
    void kruskalMST(std::ofstream& output);
    void readFromFile(const std::string& filename);
    void printMSTAdjacencyMatrix(const std::string& filename);
};

void generateImage(const std::string& dotFile);
bool validateArguments(int argc, char* argv[], std::string& inputFile, std::string& dotFile, std::string& matrixFile);

#endif