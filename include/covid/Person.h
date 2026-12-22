#pragma once
#include <string>

namespace covid {
struct Person {
    int id{};
    std::string name;
    char gender{'U'};
    int neighborhoodId{};
    int age{};
    bool covidPositive{};
    bool chronicCondition{};
    bool cameFromOutside{};
};
} // namespace covid
