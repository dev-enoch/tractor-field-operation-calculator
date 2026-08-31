#include "Storage.h"
#include <fstream>
#include <sstream>
#include <ctime>
#include <iostream>

Storage::Storage(const std::string& path) : filepath(path) {}

void Storage::setFilepath(const std::string& path) {
    filepath = path;
}

std::string Storage::currentTime() const {
    time_t now = std::time(nullptr);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return std::string(buf);
}

bool Storage::save(const OperationInput& input, const OperationResult& result) {
    std::ofstream file(filepath, std::ios::app);
    if (!file) return false;

    file << "=== OPERATION ===\n";
    file << input.name << "\n";
    file << static_cast<int>(input.implementType) << "\n";
    file << input.fieldLength << "\n";
    file << input.fieldWidth << "\n";
    file << input.implementWidth << "\n";
    file << input.tractorSpeed << "\n";
    file << input.fieldEfficiency << "\n";
    file << input.fuelRate << "\n";
    file << input.fuelCostPerLiter << "\n";
    file << input.laborCostPerHour << "\n";
    file << input.overlapMeters << "\n";
    file << input.coveragePercent << "\n";
    file << result.fieldAreaHa << "\n";
    file << result.coveredAreaHa << "\n";
    file << result.theoreticalCapacity << "\n";
    file << result.effectiveCapacity << "\n";
    file << result.totalHours << "\n";
    file << result.totalPasses << "\n";
    file << result.totalFuelLiters << "\n";
    file << result.fuelCost << "\n";
    file << result.laborCost << "\n";
    file << result.totalCost << "\n";
    file << result.costPerHectareCovered << "\n";
    file << currentTime() << "\n";
    file << "=== END ===\n";

    file.close();
    return true;
}

bool Storage::loadAll(std::vector<SavedRecord>& out) const {
    std::ifstream file(filepath);
    if (!file) return false;

    out.clear();
    std::string line;

    while (std::getline(file, line)) {
        if (line != "=== OPERATION ===") continue;

        SavedRecord rec;

        std::getline(file, rec.input.name);

        int impType;
        file >> impType;
        rec.input.implementType = static_cast<ImplementType>(impType);
        file >> rec.input.fieldLength;
        file >> rec.input.fieldWidth;
        file >> rec.input.implementWidth;
        file >> rec.input.tractorSpeed;
        file >> rec.input.fieldEfficiency;
        file >> rec.input.fuelRate;
        file >> rec.input.fuelCostPerLiter;
        file >> rec.input.laborCostPerHour;
        file >> rec.input.overlapMeters;
        file >> rec.input.coveragePercent;
        file >> rec.result.fieldAreaHa;
        file >> rec.result.coveredAreaHa;
        file >> rec.result.theoreticalCapacity;
        file >> rec.result.effectiveCapacity;
        file >> rec.result.totalHours;
        file >> rec.result.totalPasses;
        file >> rec.result.totalFuelLiters;
        file >> rec.result.fuelCost;
        file >> rec.result.laborCost;
        file >> rec.result.totalCost;
        file >> rec.result.costPerHectareCovered;
        file.ignore();
        std::getline(file, rec.timestamp);

        std::getline(file, line); // === END ===

        out.push_back(rec);
    }

    file.close();
    return true;
}

bool Storage::writeAll(const std::vector<SavedRecord>& records) const {
    std::ofstream file(filepath, std::ios::trunc);
    if (!file) return false;

    for (const auto& rec : records) {
        file << "=== OPERATION ===\n";
        file << rec.input.name << "\n";
        file << static_cast<int>(rec.input.implementType) << "\n";
        file << rec.input.fieldLength << "\n";
        file << rec.input.fieldWidth << "\n";
        file << rec.input.implementWidth << "\n";
        file << rec.input.tractorSpeed << "\n";
        file << rec.input.fieldEfficiency << "\n";
        file << rec.input.fuelRate << "\n";
        file << rec.input.fuelCostPerLiter << "\n";
        file << rec.input.laborCostPerHour << "\n";
        file << rec.input.overlapMeters << "\n";
        file << rec.input.coveragePercent << "\n";
        file << rec.result.fieldAreaHa << "\n";
        file << rec.result.coveredAreaHa << "\n";
        file << rec.result.theoreticalCapacity << "\n";
        file << rec.result.effectiveCapacity << "\n";
        file << rec.result.totalHours << "\n";
        file << rec.result.totalPasses << "\n";
        file << rec.result.totalFuelLiters << "\n";
        file << rec.result.fuelCost << "\n";
        file << rec.result.laborCost << "\n";
        file << rec.result.totalCost << "\n";
        file << rec.result.costPerHectareCovered << "\n";
        file << rec.timestamp << "\n";
        file << "=== END ===\n";
    }

    file.close();
    return true;
}

bool Storage::deleteAt(int index) {
    std::vector<SavedRecord> records;
    if (!loadAll(records)) return false;
    if (index < 0 || index >= static_cast<int>(records.size())) return false;

    records.erase(records.begin() + index);
    return writeAll(records);
}

int Storage::count() const {
    std::vector<SavedRecord> records;
    loadAll(records);
    return static_cast<int>(records.size());
}
