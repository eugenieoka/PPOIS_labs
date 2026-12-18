#pragma once

#include <iostream>
#include <vector>

#include "generic/algorithms/SortableRecord.h"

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

    int promptAlgorithm();
    int promptSortCriterion();
    std::string promptLine(const std::string& label, const std::string& defaultValue);
    int promptInt(const std::string& label, int defaultValue);

    std::istream& input_;
    std::ostream& output_;
    std::vector<SortableRecord> records_;
    bool inputClosed_ = false;
};

} // namespace generic::cli
