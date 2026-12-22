#include "covid/FileManager.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace covid {
namespace {
int toInt(const std::string& value, const std::string& context) {
    try {
        std::size_t used = 0;
        int result = std::stoi(value, &used);
        if (used != value.size()) throw std::invalid_argument("extra");
        return result;
    } catch (...) {
        throw std::runtime_error("Invalid integer in " + context + ": '" + value + "'");
    }
}
}

std::vector<std::vector<std::string>> FileManager::readCsv(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open file: " + path.string());

    std::vector<std::vector<std::string>> rows;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream stream(line);
        std::vector<std::string> row;
        std::string cell;
        while (std::getline(stream, cell, ',')) row.push_back(cell);
        if (!row.empty() && !row.back().empty() && row.back().back() == '\r')
            row.back().pop_back();
        rows.push_back(std::move(row));
    }
    if (rows.empty()) throw std::runtime_error("Empty CSV file: " + path.string());
    return rows;
}

Matrix FileManager::readMatrix(const std::filesystem::path& path,
                               const std::vector<Person>& people) {
    const auto rows = readCsv(path);
    const std::size_t n = people.size();
    if (rows.size() != n + 1 || rows[0].size() != n + 1)
        throw std::runtime_error("Matrix dimensions do not match people count: " + path.string());

    for (std::size_t j = 0; j < n; ++j) {
        if (toInt(rows[0][j + 1], path.string()) != people[j].id)
            throw std::runtime_error("Column ID order mismatch: " + path.string());
    }

    Matrix matrix(n, std::vector<int>(n));
    for (std::size_t i = 0; i < n; ++i) {
        if (rows[i + 1].size() != n + 1 ||
            toInt(rows[i + 1][0], path.string()) != people[i].id)
            throw std::runtime_error("Row ID/order mismatch: " + path.string());
        for (std::size_t j = 0; j < n; ++j)
            matrix[i][j] = toInt(rows[i + 1][j + 1], path.string());
    }
    return matrix;
}

Dataset FileManager::load(const std::filesystem::path& directory) {
    Dataset data;
    const auto peopleRows = readCsv(directory / "people.csv");
    if (peopleRows.size() < 2) throw std::runtime_error("people.csv has no data rows.");

    for (std::size_t i = 1; i < peopleRows.size(); ++i) {
        const auto& r = peopleRows[i];
        if (r.size() != 8) throw std::runtime_error("people.csv: expected 8 columns.");
        Person p;
        p.id = toInt(r[0], "people.csv");
        p.name = r[1];
        if (r[2].size() != 1) throw std::runtime_error("Invalid gender for person.");
        p.gender = r[2][0];
        p.neighborhoodId = toInt(r[3], "people.csv");
        p.age = toInt(r[4], "people.csv");
        p.covidPositive = toInt(r[5], "people.csv") == 1;
        p.chronicCondition = toInt(r[6], "people.csv") == 1;
        p.cameFromOutside = toInt(r[7], "people.csv") == 1;
        if (p.id <= 0 || p.age < 0 || p.neighborhoodId <= 0)
            throw std::runtime_error("Invalid person data for ID " + std::to_string(p.id));
        data.people.push_back(std::move(p));
    }

    for (std::size_t i = 1; i < data.people.size(); ++i)
        if (data.people[i - 1].id >= data.people[i].id)
            throw std::runtime_error("Person IDs must be unique and sorted ascending.");

    data.relationships = readMatrix(directory / "relationships.csv", data.people);
    for (int day = 0; day < 4; ++day)
        data.dailyContacts[day] = readMatrix(directory / ("contacts_day" + std::to_string(day + 1) + ".csv"), data.people);

    const auto maskRows = readCsv(directory / "mask_usage.csv");
    if (maskRows.size() != data.people.size() + 1)
        throw std::runtime_error("mask_usage.csv row count does not match people.");
    data.maskUsage.assign(data.people.size(), std::vector<int>(4));
    for (std::size_t i = 0; i < data.people.size(); ++i) {
        const auto& r = maskRows[i + 1];
        if (r.size() != 5 || toInt(r[0], "mask_usage.csv") != data.people[i].id)
            throw std::runtime_error("Invalid mask_usage.csv row or person ID order.");
        for (int day = 0; day < 4; ++day) {
            int value = toInt(r[day + 1], "mask_usage.csv");
            if (value != 0 && value != 1) throw std::runtime_error("Mask values must be 0 or 1.");
            data.maskUsage[i][day] = value;
        }
    }

    for (std::size_t i = 0; i < data.people.size(); ++i) {
        if (data.relationships[i][i] != 0) throw std::runtime_error("Relationship diagonal must be zero.");
        for (std::size_t j = 0; j < data.people.size(); ++j) {
            if (data.relationships[i][j] < 0 || data.relationships[i][j] > 3)
                throw std::runtime_error("Relationship degree must be between 0 and 3.");
            for (const auto& day : data.dailyContacts)
                if (day[i][j] != 0 && day[i][j] != 1)
                    throw std::runtime_error("Contact matrix values must be 0 or 1.");
        }
    }
    return data;
}
} // namespace covid
