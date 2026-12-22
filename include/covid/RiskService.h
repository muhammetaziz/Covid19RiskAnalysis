#pragma once
#include "covid/FileManager.h"
#include "covid/QuickSort.h"
#include <vector>

namespace covid {
class RiskService {
public:
    explicit RiskService(const Dataset& dataset);
    std::vector<Score> calculatePersonRisks() const;
    std::vector<Score> calculateNeighborhoodRisks() const;
    std::vector<Score> calculateNeighborhoodAverageRisks() const;
    std::vector<Score> findIndexCases() const;
    std::vector<int> findContactsOfPositiveCases() const;
private:
    const Dataset& data_;
    static double ageFactor(int age);
    static double chronicFactor(bool hasCondition);
    static double relationshipFactor(int degree);
    static double maskFactor(int usesMask);
    double interactionScore(std::size_t source, std::size_t target) const;
};
} // namespace covid
