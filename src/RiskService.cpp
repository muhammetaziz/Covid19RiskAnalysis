#include "covid/RiskService.h"
#include <algorithm>
#include <map>
#include <stdexcept>

namespace covid {
RiskService::RiskService(const Dataset& dataset) : data_(dataset) {}

double RiskService::ageFactor(int age) {
    if (age <= 5) return 0.2;
    if (age <= 20) return 0.5;
    if (age <= 55) return 1.0;
    if (age <= 75) return 1.7;
    return 2.0;
}
double RiskService::chronicFactor(bool hasCondition) { return hasCondition ? 1.7 : 1.0; }
double RiskService::relationshipFactor(int degree) {
    switch (degree) {
        case 0: return 1.0;
        case 1: return 1.2;
        case 2: return 1.5;
        case 3: return 1.9;
        default: throw std::runtime_error("Relationship degree must be between 0 and 3.");
    }
}
double RiskService::maskFactor(int usesMask) {
    if (usesMask == 0) return 3.0;
    if (usesMask == 1) return 1.0;
    throw std::runtime_error("Mask usage must be 0 or 1.");
}
double RiskService::interactionScore(std::size_t source, std::size_t target) const {
    double total = 0.0;
    for (std::size_t day = 0; day < 4; ++day) {
        if (data_.dailyContacts[day][source][target] == 1) {
            total += relationshipFactor(data_.relationships[source][target]) *
                     maskFactor(data_.maskUsage[source][day]);
        }
    }
    return total;
}

std::vector<Score> RiskService::calculatePersonRisks() const {
    std::vector<Score> result;
    result.reserve(data_.people.size());
    for (std::size_t i = 0; i < data_.people.size(); ++i) {
        double interactions = 0.0;
        for (std::size_t j = 0; j < data_.people.size(); ++j)
            interactions += interactionScore(i, j);
        const auto& person = data_.people[i];
        result.push_back({person.id, ageFactor(person.age) *
                                      chronicFactor(person.chronicCondition) * interactions});
    }
    quickSortDescending(result, 0, static_cast<int>(result.size()) - 1);
    return result;
}

std::vector<Score> RiskService::calculateNeighborhoodRisks() const {
    std::map<int, double> totals;
    for (std::size_t i = 0; i < data_.people.size(); ++i) {
        double interactions = 0.0;
        for (std::size_t j = 0; j < data_.people.size(); ++j)
            interactions += interactionScore(i, j);
        const auto& p = data_.people[i];
        totals[p.neighborhoodId] += ageFactor(p.age) * chronicFactor(p.chronicCondition) * interactions;
    }
    std::vector<Score> result;
    for (const auto& [id, score] : totals) result.push_back({id, score});
    quickSortDescending(result, 0, static_cast<int>(result.size()) - 1);
    return result;
}

std::vector<Score> RiskService::calculateNeighborhoodAverageRisks() const {
    std::map<int, std::pair<double, int>> aggregates;
    const auto personScores = calculatePersonRisks();
    for (const auto& score : personScores) {
        auto it = std::find_if(data_.people.begin(), data_.people.end(),
                               [&](const Person& p) { return p.id == score.id; });
        if (it != data_.people.end()) {
            aggregates[it->neighborhoodId].first += score.value;
            aggregates[it->neighborhoodId].second++;
        }
    }
    std::vector<Score> result;
    for (const auto& [id, aggregate] : aggregates)
        result.push_back({id, aggregate.second ? aggregate.first / aggregate.second : 0.0});
    quickSortDescending(result, 0, static_cast<int>(result.size()) - 1);
    return result;
}

std::vector<Score> RiskService::findIndexCases() const {
    std::vector<Score> result;
    for (std::size_t i = 0; i < data_.people.size(); ++i) {
        const auto& p = data_.people[i];
        if (p.cameFromOutside && p.covidPositive) {
            double total = 0.0;
            for (std::size_t j = 0; j < data_.people.size(); ++j)
                total += interactionScore(i, j);
            result.push_back({p.id, total});
        }
    }
    quickSortDescending(result, 0, static_cast<int>(result.size()) - 1);
    return result;
}

std::vector<int> RiskService::findContactsOfPositiveCases() const {
    std::vector<int> contacts;
    for (std::size_t i = 0; i < data_.people.size(); ++i) {
        if (!data_.people[i].covidPositive) continue;
        for (std::size_t j = 0; j < data_.people.size(); ++j) {
            bool contacted = false;
            for (const auto& day : data_.dailyContacts)
                if (day[i][j] == 1) { contacted = true; break; }
            if (contacted && !data_.people[j].covidPositive)
                contacts.push_back(data_.people[j].id);
        }
    }
    std::sort(contacts.begin(), contacts.end());
    contacts.erase(std::unique(contacts.begin(), contacts.end()), contacts.end());
    return contacts;
}
} // namespace covid
