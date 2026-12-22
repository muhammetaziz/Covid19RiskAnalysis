#include "covid/FileManager.h"
#include "covid/RiskService.h"
#include <exception>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    try {
        const std::filesystem::path dataDirectory =
            (argc > 1) ? argv[1] : std::filesystem::path("data");

        const auto dataset = covid::FileManager::load(dataDirectory);
        const covid::RiskService service(dataset);

        std::cout << "========================================\n"
                  << " COVID-19 CONTACT & RISK ANALYSIS\n"
                  << "========================================\n"
                  << "Loaded people: " << dataset.people.size() << "\n\n";

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "TOP INDIVIDUAL RISK SCORES\n";
        for (const auto& score : service.calculatePersonRisks()) {
            std::cout << "Person " << score.id << " : " << score.value << '\n';
        }

        std::cout << "\nNEIGHBORHOOD TOTAL RISK SCORES\n";
        for (const auto& score : service.calculateNeighborhoodRisks())
            std::cout << "Neighborhood " << score.id << " : " << score.value << '\n';

        std::cout << "\nNEIGHBORHOOD AVERAGE RISK SCORES\n";
        for (const auto& score : service.calculateNeighborhoodAverageRisks())
            std::cout << "Neighborhood " << score.id << " : " << score.value << '\n';

        std::cout << "\nINDEX CASE CANDIDATES (outside + positive)\n";
        for (const auto& score : service.findIndexCases())
            std::cout << "Person " << score.id << " : " << score.value << '\n';

        std::cout << "\nUNIQUE CONTACTS OF POSITIVE CASES\n";
        for (int id : service.findContactsOfPositiveCases())
            std::cout << id << '\n';

        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Application error: " << ex.what() << '\n';
        return 1;
    }
}
