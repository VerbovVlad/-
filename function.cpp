#include "header.h"
#include <stdexcept>
#include <cstdlib>
#include <iomanip>

DisjointSet::DisjointSet(int n) {
    parent.resize(n);
    for (int i = 0; i < n; i++) {
        parent[i] = i;
    }
}

int DisjointSet::find(int u) {
    while (u != parent[u]) {
        u = parent[u];
    }
    return u;
}

void DisjointSet::unionSets(int u, int v) {
    int rootU = find(u);
    int rootV = find(v);

    if (rootU != rootV) {
        parent[rootV] = rootU;
    }
}

Graph::Graph() : V(0) {}

void Graph::addEdge(int u, int v, int weight) {
    edges.push_back({ weight, {u, v} });
}

void Graph::readFromFile(const std::string& filename) {
    std::ifstream input(filename);

    int E;
    input >> V >> E;

    edges.clear();

    for (int i = 0; i < E; i++) {
        int u, v, weight;
        input >> u >> v >> weight;
        addEdge(u, v, weight);
    }

    input.close();
}

void Graph::kruskalMST(std::ofstream& output) {
    std::sort(edges.begin(), edges.end());

    DisjointSet ds(V);
    mst.clear();
    int totalWeight = 0;

    for (auto& edge : edges) {
        int weight = edge.first;
        int u = edge.second.first;
        int v = edge.second.second;

        if (ds.find(u) != ds.find(v)) {
            mst.push_back(edge);
            totalWeight += weight;
            ds.unionSets(u, v);
        }

        if (mst.size() == V - 1) {
            break;
        }
    }

    output << "graph MST {" << std::endl;
    output << "    node [shape=circle];" << std::endl;

    for (int i = 0; i < V; i++) {
        output << "    " << i << ";" << std::endl;
    }

    for (auto& edge : mst) {
        int weight = edge.first;
        int u = edge.second.first;
        int v = edge.second.second;
        output << "    " << u << " -- " << v << " [label=\"" << weight << "\", color=red, penwidth=2];" << std::endl;
    }

    for (auto& edge : edges) {
        int weight = edge.first;
        int u = edge.second.first;
        int v = edge.second.second;

        bool inMST = false;
        for (auto& mstEdge : mst) {
            if ((mstEdge.second.first == u && mstEdge.second.second == v) ||
                (mstEdge.second.first == v && mstEdge.second.second == u)) {
                inMST = true;
                break;
            }
        }

        if (!inMST) {
            output << "    " << u << " -- " << v << " [label=\"" << weight << "\", color=gray, style=dashed];" << std::endl;
        }
    }

    output << "    labelloc=\"t\";" << std::endl;
    output << "    label=\"Minimum Spanning Tree (Kruskal's Algorithm)\\nTotal Weight: " << totalWeight << "\";" << std::endl;
    output << "}" << std::endl;
}

void Graph::printMSTAdjacencyMatrix(const std::string& filename) {
    std::ofstream out(filename);

    std::vector<std::vector<int>> matrix(V, std::vector<int>(V, 0));

    for (auto& edge : mst) {
        int weight = edge.first;
        int u = edge.second.first;
        int v = edge.second.second;

        matrix[u][v] = weight;
        matrix[v][u] = weight;
    }

    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            out << matrix[i][j];
            if (j < V - 1) {
                out << " ";
            }
        }
        out << std::endl;
    }

    out.close();
}

void generateImage(const std::string& dotFile) {
    std::string command = "dot -Tpng \"" + dotFile + "\" -o \"" + dotFile.substr(0, dotFile.find_last_of('.')) + ".png\"";
    system(command.c_str());
}

bool validateArguments(int argc, char* argv[], std::string& inputFile, std::string& dotFile, std::string& matrixFile) {
    if (argc != 4) {
        std::cerr << "Error: Invalid number of arguments!" << std::endl;
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_dot_file> <output_matrix_file>" << std::endl;
        std::cerr << "Example: " << argv[0] << " input.txt output.dot matrix.txt" << std::endl;
        return false;
    }

    inputFile = argv[1];
    dotFile = argv[2];
    matrixFile = argv[3];

    return true;
}