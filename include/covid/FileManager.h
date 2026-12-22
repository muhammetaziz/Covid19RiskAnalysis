#pragma once
#include "covid/Person.h"
#include <array>
#include <filesystem>
#include <vector>

namespace covid {
using Matrix = std::vector<std::vector<int>>;
struct Dataset {
    std::vector<Person> people;
    Matrix relationships;
    std::array<Matrix, 4> dailyContacts;
    Matrix maskUsage; // rows: people, columns: four days
};

class FileManager {
public:
    static Dataset load(const std::filesystem::path& dataDirectory);
private:
    static std::vector<std::vector<std::string>> readCsv(const std::filesystem::path& path);
    static Matrix readMatrix(const std::filesystem::path& path,
                             const std::vector<Person>& people);
};
} // namespace covid
