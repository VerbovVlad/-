#include "header.h"
#include <stdexcept>
//Реализовать алгоритм поиска минимального остовного дерева.  Вывод должен быть совместим с graphviz.
int main(int argc, char* argv[]) {
    std::string inputFile, dotFile, matrixFile;

    if (!validateArguments(argc, argv, inputFile, dotFile, matrixFile)) {
        return 1;
    }

    std::cout << "  Input file:  " << inputFile << std::endl;
    std::cout << "  Graphviz file: " << dotFile << std::endl;
    std::cout << "  Matrix file:   " << matrixFile << std::endl << std::endl;

    Graph graph;
    graph.readFromFile(inputFile);

    std::ofstream output(dotFile);

    std::cout << "Running Kruskal's algorithm..." << std::endl;
    graph.kruskalMST(output);
    output.close();

    std::cout << " Minimum Spanning Tree saved to: " << dotFile << std::endl;

    graph.printMSTAdjacencyMatrix(matrixFile);
    std::cout << " MST Adjacency matrix saved to: " << matrixFile << std::endl;

    std::cout << std::endl;
    generateImage(dotFile);
    std::cout << " Image generated: " << dotFile.substr(0, dotFile.find_last_of('.')) << ".png" << std::endl;

    std::cout << std::endl << "Program completed successfully!" << std::endl;
    return 0;
}