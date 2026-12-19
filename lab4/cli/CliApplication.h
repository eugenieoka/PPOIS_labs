#pragma once

#include <iostream>
#include <string>
#include <vector>

#include "generic/algorithms/SortableRecord.h"
#include "generic/containers/Graph.h"

namespace generic::cli {

class CliApplication {
public:
    explicit CliApplication(std::istream& input = std::cin, std::ostream& output = std::cout);
    int run();

private:
    void printMainMenu() const;
    void runSortingMenu();
    void sortIntegerArray();
    void sortStringVector();
    void sortRecords();
    void showRecords() const;
    void addRecord();
    void clearRecords();
    void runSortingDemo();

    void runGraphMenu();
    void addGraphVertex();
    void addGraphEdge();
    void removeGraphVertex();
    void removeGraphEdge();
    void removeGraphVertexByIterator();
    void removeGraphEdgeByIterator();
    void showGraphVertices() const;
    void showGraphEdges() const;
    void showIncidentAndAdjacent();
    void showGraphDetails();
    void clearGraph();
    void runGraphCopyDemo();
    void loadDemoGraph();

    int promptAlgorithm();
    int promptSortCriterion();
    std::string promptLine(const std::string& label, const std::string& defaultValue);
    int promptInt(const std::string& label, int defaultValue);

    std::istream& input_;
    std::ostream& output_;
    std::vector<SortableRecord> records_;
    Graph<std::string> graph_;
    bool inputClosed_ = false;
};

} // namespace generic::cli
