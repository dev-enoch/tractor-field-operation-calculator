#include "CLI.h"
#include "Implement.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <sstream>

// ============ STATIC UTILITY ============

void CLI::clearScreen() {
    std::cout << "\033[2J\033[1;1H";
}

std::string CLI::drawLine(int width, char c) {
    return std::string(width, c) + "\n";
}

void CLI::drawBox(const std::string& title) {
    int w = static_cast<int>(title.length()) + 6;
    std::cout << "\033[36m+" << std::string(w, '-') << "+\033[0m\n";
    std::cout << "\033[36m|\033[0m  \033[1m" << title << "\033[0m";
    int pad = w - static_cast<int>(title.length()) - 3;
    for (int i = 0; i < pad; i++) std::cout << " ";
    std::cout << "\033[36m|\033[0m\n";
    std::cout << "\033[36m+" << std::string(w, '-') << "+\033[0m\n";
}

double CLI::readDouble(const std::string& prompt, double min) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value > min) return value;
        std::cout << "\033[31m  Invalid input. Must be > " << min << ".\033[0m\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double CLI::readWithDefault(const std::string& prompt, double defaultVal) {
    std::cout << prompt;
    std::string line;
    if (std::cin.peek() == '\n') std::cin.ignore();
    std::getline(std::cin, line);
    if (line.empty()) return defaultVal;
    try { return std::stod(line); }
    catch (...) { return defaultVal; }
}

std::string CLI::readString(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::cin.ignore();
    std::getline(std::cin, s);
    if (s.empty()) s = "Unnamed Operation";
    return s;
}

ImplementType CLI::selectImplement() {
    const auto& reg = ImplementRegistry::instance();

    std::cout << "\n\033[33m\033[1m  AVAILABLE IMPLEMENTS\033[0m\n";
    std::cout << "  " << drawLine(58, '-');
    std::cout << "  " << std::left << std::setw(4) << "#"
              << std::setw(22) << "Name"
              << std::setw(8) << "Width"
              << std::setw(8) << "Speed"
              << std::setw(6) << "Eff"
              << "Fuel\n";
    std::cout << "  " << drawLine(58, '-');

    for (int i = 0; i < reg.count(); i++) {
        const auto& imp = reg.all()[i];
        std::cout << "  \033[36m" << std::setw(2) << (i + 1)
                  << "\033[0m. " << std::setw(22) << imp.name;
        if (imp.defaultWidth == 0) {
            std::cout << "\033[2m       (user-defined)\033[0m\n";
        } else {
            std::cout << std::setw(8) << imp.defaultWidth
                      << std::setw(8) << imp.defaultSpeed
                      << std::setw(6) << imp.defaultEfficiency
                      << imp.defaultFuelRate << "\n";
        }
    }
    std::cout << "  " << drawLine(58, '-');

    int choice;
    std::cout << "\n  Select (1-" << reg.count() << "): ";
    std::cin >> choice;
    while (choice < 1 || choice > reg.count()) {
        std::cout << "\033[31m  Invalid. Try again: \033[0m";
        std::cin >> choice;
    }
    return static_cast<ImplementType>(choice - 1);
}

// ============ MAIN FLOW ============

void CLI::showHeader() {
    clearScreen();
    std::cout << "\033[32m\033[1m";
    std::cout << "==================================================\n";
    std::cout << "     TRACTOR FIELD OPERATION CALCULATOR v3.0      \n";
    std::cout << "         Computer Engineering - UniMaid            \n";
    std::cout << "==================================================\n";
    std::cout << "\033[0m";
}

void CLI::showMenu() {
    std::cout << "\n\033[36m\033[1m  MAIN MENU\033[0m\n";
    std::cout << "  " << drawLine(42, '-');
    std::cout << "  \033[32m1.\033[0m Single Field Operation\n";
    std::cout << "  \033[32m2.\033[0m Compare Two Operations\n";
    std::cout << "  \033[32m3.\033[0m Save Current Operation\n";
    std::cout << "  \033[32m4.\033[0m Load Saved Operation\n";
    std::cout << "  \033[32m5.\033[0m View All Saved Operations\n";
    std::cout << "  \033[32m6.\033[0m Delete Saved Operation\n";
    std::cout << "  \033[33m7.\033[0m Exit\n";
    std::cout << "  " << drawLine(42, '-');
}

void CLI::pressEnter() {
    std::cout << "\n\033[2mPress Enter to continue...\033[0m";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
    clearScreen();
}

OperationInput CLI::promptInput(const std::string& label) {
    OperationInput input;

    std::cout << "\n\033[34m\033[1m  " << label << "\033[0m\n";
    std::cout << "  " << drawLine(42, '.');

    // Name
    std::cout << "\n  Operation name: ";
    std::cin.ignore();
    std::getline(std::cin, input.name);
    if (input.name.empty()) input.name = "Unnamed Operation";

    // Implement
    input.implementType = selectImplement();
    const auto& imp = ImplementRegistry::instance().get(input.implementType);

    // Field dimensions
    input.fieldLength = readDouble("  Field length (m): ", 0);
    input.fieldWidth = readDouble("  Field width (m): ", 0);

    // Implement specs
    bool isCustom = (imp.defaultWidth == 0);
    if (isCustom) {
        input.implementWidth = readDouble("  Implement width (m): ", 0);
        input.tractorSpeed = readDouble("  Tractor speed (km/h): ", 0);
        input.fieldEfficiency = readDouble("  Field efficiency (%): ", 0);
        input.fuelRate = readDouble("  Fuel rate (L/h): ", 0);
    } else {
        input.implementWidth = readWithDefault(
            "  Implement width (m) [" + std::to_string(imp.defaultWidth) + "]: ",
            imp.defaultWidth);
        input.tractorSpeed = readWithDefault(
            "  Tractor speed (km/h) [" + std::to_string(imp.defaultSpeed) + "]: ",
            imp.defaultSpeed);
        input.fieldEfficiency = readWithDefault(
            "  Field efficiency (%) [" + std::to_string(imp.defaultEfficiency) + "]: ",
            imp.defaultEfficiency);
        input.fuelRate = readWithDefault(
            "  Fuel rate (L/h) [" + std::to_string(imp.defaultFuelRate) + "]: ",
            imp.defaultFuelRate);
    }

    // Costs
    input.fuelCostPerLiter = readDouble("  Fuel cost (N/L): ", 0);
    input.laborCostPerHour = readDouble("  Labor cost (N/h): ", 0);
    input.overlapMeters = readWithDefault("  Overlap (m) [0.1]: ", 0.1);

    // Coverage
    std::cout << "\n  \033[33mPARTIAL FIELD COVERAGE\033[0m\n";
    input.coveragePercent = readDouble("  Coverage % (1-100): ", 0);
    while (input.coveragePercent < 1 || input.coveragePercent > 100) {
        std::cout << "\033[31m  Must be 1-100: \033[0m";
        std::cin >> input.coveragePercent;
    }

    std::cout << "  " << drawLine(42, '.');
    return input;
}

// ============ HANDLERS ============

void CLI::handleSingleOperation() {
    lastInput = promptInput("ENTER FIELD PARAMETERS");
    lastResult = Calculator::compute(lastInput);
    Calculator::printResult(lastInput, lastResult);
    hasLastOperation = true;
}

void CLI::handleCompare() {
    OperationInput a = promptInput("=== OPERATION A ===");
    OperationResult ra = Calculator::compute(a);
    OperationInput b = promptInput("=== OPERATION B ===");
    OperationResult rb = Calculator::compute(b);
    Calculator::printComparison(a, ra, b, rb);
}

void CLI::handleSave() {
    if (!hasLastOperation) {
        std::cout << "\n\033[33m  No operation to save. Run a calculation first.\033[0m\n";
        return;
    }
    if (storage.save(lastInput, lastResult)) {
        std::cout << "\n\033[32m\033[1m  Saved successfully!\033[0m\n";
    } else {
        std::cout << "\n\033[31m  Error saving.\033[0m\n";
    }
}

void CLI::handleLoad() {
    std::vector<SavedRecord> records;
    if (!storage.loadAll(records) || records.empty()) {
        std::cout << "\n\033[33m  No saved operations found.\033[0m\n";
        return;
    }

    std::cout << "\n  Saved operations:\n\n";
    for (size_t i = 0; i < records.size(); i++) {
        std::cout << "  " << (i + 1) << ". " << records[i].input.name
                  << " (" << ImplementRegistry::instance().name(records[i].input.implementType) << ")\n";
    }

    std::cout << "\n  Load which (0 = cancel): ";
    int sel;
    std::cin >> sel;
    if (sel > 0 && sel <= static_cast<int>(records.size())) {
        lastInput = records[sel - 1].input;
        lastResult = records[sel - 1].result;
        hasLastOperation = true;
        std::cout << "\n\033[32m  Loaded: " << lastInput.name << "\033[0m\n";
        Calculator::printResult(lastInput, lastResult);
    }
}

void CLI::handleViewAll() {
    std::vector<SavedRecord> records;
    if (!storage.loadAll(records) || records.empty()) {
        std::cout << "\n\033[33m  No saved operations found.\033[0m\n";
        return;
    }

    drawBox("SAVED OPERATIONS (" + std::to_string(records.size()) + ")");
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n  " << std::left
              << std::setw(5) << "#" << std::setw(26) << "Name"
              << std::setw(16) << "Implement" << std::setw(10) << "Area"
              << std::setw(12) << "Total Cost" << "Saved\n";
    std::cout << "  " << drawLine(78, '-');

    for (size_t i = 0; i < records.size(); i++) {
        std::string impName = ImplementRegistry::instance().name(records[i].input.implementType);
        if (impName.length() > 14) impName = impName.substr(0, 14);

        std::cout << "  \033[36m" << std::setw(3) << (i + 1)
                  << "\033[0m " << std::setw(26) << records[i].input.name.substr(0, 25)
                  << std::setw(16) << impName
                  << std::setw(10) << records[i].result.coveredAreaHa
                  << "N" << std::setw(11) << records[i].result.totalCost
                  << "\033[2m" << records[i].timestamp.substr(0, 19) << "\033[0m\n";
    }
    std::cout << "  " << drawLine(78, '-');

    std::cout << "\n  View details (0 = skip): ";
    int sel;
    std::cin >> sel;
    if (sel > 0 && sel <= static_cast<int>(records.size())) {
        Calculator::printResult(records[sel - 1].input, records[sel - 1].result);
        std::cout << "\n\033[2m  Saved at: " << records[sel - 1].timestamp << "\033[0m\n";
    }
}

void CLI::handleDelete() {
    std::vector<SavedRecord> records;
    if (!storage.loadAll(records) || records.empty()) {
        std::cout << "\n\033[33m  No saved operations to delete.\033[0m\n";
        return;
    }

    drawBox("DELETE OPERATION");
    std::cout << "\n  " << std::left << std::setw(5) << "#"
              << std::setw(30) << "Name" << "Saved\n";
    std::cout << "  " << drawLine(58, '-');

    for (size_t i = 0; i < records.size(); i++) {
        std::cout << "  \033[36m" << std::setw(3) << (i + 1)
                  << "\033[0m " << std::setw(30) << records[i].input.name.substr(0, 29)
                  << "\033[2m" << records[i].timestamp.substr(0, 19) << "\033[0m\n";
    }
    std::cout << "  " << drawLine(58, '-');

    std::cout << "\n  Delete which (0 = cancel): ";
    int sel;
    std::cin >> sel;

    if (sel <= 0 || sel > static_cast<int>(records.size())) {
        std::cout << "\033[2m  Cancelled.\033[0m\n";
        return;
    }

    if (storage.deleteAt(sel - 1)) {
        std::cout << "\n\033[32m\033[1m  Deleted successfully!\033[0m\n";
    } else {
        std::cout << "\n\033[31m  Error deleting.\033[0m\n";
    }
}

// ============ MAIN LOOP ============

void CLI::run() {
    hasLastOperation = false;
    int choice;

    do {
        showHeader();
        showMenu();
        std::cout << "\n  Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: handleSingleOperation(); pressEnter(); break;
            case 2: handleCompare(); pressEnter(); break;
            case 3: handleSave(); pressEnter(); break;
            case 4: handleLoad(); pressEnter(); break;
            case 5: handleViewAll(); pressEnter(); break;
            case 6: handleDelete(); pressEnter(); break;
            case 7:
                std::cout << "\n\033[32m\033[1m  Goodbye! Stay sharp out there.\n\033[0m";
                break;
            default:
                std::cout << "\n\033[31m  Invalid choice.\033[0m\n";
        }
    } while (choice != 7);
}
