#pragma once
#include <vector>

namespace covid {
struct Score {
    int id{};
    double value{};
};

// Sorts scores in descending order using Quick Sort.
void quickSortDescending(std::vector<Score>& values, int left, int right);
} // namespace covid
