#include "covid/QuickSort.h"
#include <utility>

namespace covid {
namespace {
int partition(std::vector<Score>& values, int left, int right) {
    const double pivot = values[right].value;
    int i = left - 1;
    for (int j = left; j < right; ++j) {
        if (values[j].value >= pivot) {
            ++i;
            std::swap(values[i], values[j]);
        }
    }
    std::swap(values[i + 1], values[right]);
    return i + 1;
}
}
void quickSortDescending(std::vector<Score>& values, int left, int right) {
    if (left >= right) return;
    const int pivot = partition(values, left, right);
    quickSortDescending(values, left, pivot - 1);
    quickSortDescending(values, pivot + 1, right);
}
} // namespace covid
