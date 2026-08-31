/*
 * Tractor Field Operation Calculator v2.0
 * Enhanced Edition - Fancy CLI, Multiple Implements, Partial Coverage, Save/Load
 * Computer Engineering - UniMaid
 */

#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstring>
#include <string>
#include <fstream>
#include <vector>
#include <ctime>
using namespace std;

// ============ ANSI COLOR CODES ============
const string RESET   = "\033[0m";
const string BOLD    = "\033[1m";
const string DIM     = "\033[2m";
const string RED     = "\033[31m";
const string GREEN   = "\033[32m";
const string YELLOW  = "\033[33m";
const string BLUE    = "\033[34m";
const string MAGENTA = "\033[35m";
const string CYAN    = "\033[36m";
const string WHITE   = "\033[37m";
const string BG_GREEN = "\033[42;30m";
const string BG_BLUE  = "\033[44;37m";
const string BG_YELLOW = "\033[43;30m";

// ============ STRUCTURES ============
struct Implement {
    string name;
    double typicalWidth;    // meters
    double typicalSpeed;    // km/h
    double typicalEfficiency; // percent
    double typicalFuelRate; // L/h
};

struct FieldParams {
    string operationName;
    int implementType;
    double fieldLength;
    double fieldWidth;
    double implementWidth;
    double tractorSpeed;
    double fieldEfficiency;
    double fuelRate;
    double fuelCost;
    double laborCost;
    double overlap;
    double coveragePercent;  // partial coverage (1-100)
};

struct Results {
    double fieldArea;
    double coveredArea;
    double theoreticalCapacity;
    double effectiveCapacity;
    double totalTime;
    double totalPasses;
    double totalFuel;
    double fuelCostTotal;
    double laborCostTotal;
    double totalCost;
    double costPerHectare;
    double costPerHectareCovered;
};

// ============ PREDEFINED IMPLEMENTS ============
vector<Implement> implements = {
    {"Moldboard Plow",   1.2,  5.0,  80, 12.0},
    {"Disc Harrow",      2.5,  7.0,  85,  9.0},
    {"Rotary Tiller",    1.5,  4.5,  78, 10.0},
    {"Planter / Seeder", 3.0,  6.0,  70,  8.0},
    {"Boom Sprayer",     8.0,  8.0,  65,  6.0},
    {"Fertilizer Spreader", 6.0, 7.0, 72, 6.5},
    {"Ridger",           1.0,  4.0,  82, 11.0},
    {"Cultivator",       2.0,  6.5,  80,  8.5},
    {"Baler",            2.4,  8.0,  75,  7.0},
    {"Custom",           0.0,  0.0,  0,  0.0}
};

// ============ UTILITY FUNCTIONS ============
void clearScreen() {
    cout << "\033[2J\033[1;1H";
}

string drawLine(int width = 50, char c = '=') {
    return string(width, c) + "\n";
}

void drawBox(const string &title) {
    int w = title.length() + 8;
    cout << CYAN;
    cout << "+"; drawLine(w, '-'); cout << "+\n";
    cout << "|  " << BOLD << title << RESET << CYAN;
    for (size_t i = 0; i < (size_t)(w - (int)title.length() - 3); i++) cout << " ";
    cout << "|\n";
    cout << "+"; drawLine(w, '-'); cout << "+\n";
    cout << RESET;
}

void pressEnter() {
    cout << DIM << "\nPress Enter to continue..." << RESET;
    cin.ignore();
    cin.get();
    clearScreen();
}

void printHeader() {
    clearScreen();
    cout << GREEN << BOLD;
    cout << "==================================================\n";
    cout << "     TRACTOR FIELD OPERATION CALCULATOR v2.0      \n";
    cout << "         Computer Engineering - UniMaid            \n";
    cout << "==================================================\n";
    cout << RESET;
}


double readWithDefault(double defaultVal) {
    string input;
    getline(cin, input);
    if (input.empty()) return defaultVal;
    try { return stod(input); }
    catch (...) { return defaultVal; }
}

string getCurrentTimestamp() {
    time_t now = time(nullptr);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

// ============ MENU FUNCTIONS ============
void displayMenu() {
    cout << CYAN << BOLD << "\n  MAIN MENU\n" << RESET;
    cout << drawLine(42, '-');
    cout << GREEN << "  1." << RESET << " Single Field Operation\n";
    cout << GREEN << "  2." << RESET << " Compare Two Operations\n";
    cout << GREEN << "  3." << RESET << " Save Current Operation\n";
    cout << GREEN << "  4." << RESET << " Load Saved Operation\n";
    cout << GREEN << "  5." << RESET << " View All Saved Operations\n";
    cout << GREEN << "  6." << RESET << " Delete Saved Operation\n";
    cout << YELLOW << "  7." << RESET << " Exit\n";
    cout << drawLine(42, '-');
}

void displayImplements() {
    cout << YELLOW << BOLD << "\n  AVAILABLE IMPLEMENTS\n" << RESET;
    cout << "  ----------------------------------------------\n";
    cout << left;
    cout << "  " << setw(4) << "#" << setw(22) << "Name"
         << setw(10) << "Width" << setw(8) << "Speed"
         << setw(8) << "Eff" << "Fuel\n";
    cout << "  ----------------------------------------------\n";
    cout << RESET;

    for (size_t i = 0; i < implements.size(); i++) {
        cout << "  " << CYAN << setw(2) << (i + 1) << RESET << ". ";
        if (implements[i].name == "Custom") {
            cout << setw(22) << implements[i].name
                 << DIM << "       (user-defined)" << RESET << "\n";
        } else {
            cout << setw(22) << implements[i].name
                 << setw(10) << implements[i].typicalWidth
                 << setw(8) << implements[i].typicalSpeed
                 << setw(8) << implements[i].typicalEfficiency
                 << implements[i].typicalFuelRate << "\n";
        }
    }
    cout << "  ----------------------------------------------\n";
}

// ============ INPUT FUNCTIONS ============
int selectImplement() {
    int choice;
    displayImplements();
    cout << "\n  Select implement (1-" << implements.size() << "): ";
    cin >> choice;

    while (choice < 1 || choice > (int)implements.size()) {
        cout << RED << "  Invalid choice. Try again: " << RESET;
        cin >> choice;
    }
    return choice - 1;
}

void getInput(FieldParams &p) {
    cout << BLUE << BOLD << "\n  ENTER FIELD PARAMETERS\n" << RESET;
    cout << drawLine(42, '.');

    // Operation name
    cout << "\n  Operation name (e.g. \"North Field Plowing\"): ";
    cin.ignore();
    getline(cin, p.operationName);
    if (p.operationName.empty()) p.operationName = "Unnamed Operation";

    // Implement selection
    int impIdx = selectImplement();
    p.implementType = impIdx;

    Implement &imp = implements[impIdx];

    // Field dimensions
    cout << "\n  Field length (meters): ";
    cin >> p.fieldLength;
    while (p.fieldLength <= 0) {
        cout << RED << "  Must be positive. Try again: " << RESET;
        cin >> p.fieldLength;
    }

    cout << "  Field width (meters): ";
    cin >> p.fieldWidth;
    while (p.fieldWidth <= 0) {
        cout << RED << "  Must be positive. Try again: " << RESET;
        cin >> p.fieldWidth;
    }

    // Implement width
    if (imp.name == "Custom") {
        cout << "  Implement width (meters): ";
        cin >> p.implementWidth;
    } else {
        cout << "  Implement width (meters) [" << GREEN << imp.typicalWidth << RESET << "]: ";
        p.implementWidth = readWithDefault(imp.typicalWidth);
    }

    // Tractor speed
    if (imp.name == "Custom") {
        cout << "  Tractor speed (km/h): ";
        cin >> p.tractorSpeed;
    } else {
        cout << "  Tractor speed (km/h) [" << GREEN << imp.typicalSpeed << RESET << "]: ";
        p.tractorSpeed = readWithDefault(imp.typicalSpeed);
    }

    // Field efficiency
    if (imp.name == "Custom") {
        cout << "  Field efficiency (%): ";
        cin >> p.fieldEfficiency;
    } else {
        cout << "  Field efficiency (%) [" << GREEN << imp.typicalEfficiency << RESET << "]: ";
        p.fieldEfficiency = readWithDefault(imp.typicalEfficiency);
    }

    // Fuel rate
    if (imp.name == "Custom") {
        cout << "  Fuel consumption (liters/hour): ";
        cin >> p.fuelRate;
    } else {
        cout << "  Fuel consumption (L/h) [" << GREEN << imp.typicalFuelRate << RESET << "]: ";
        p.fuelRate = readWithDefault(imp.typicalFuelRate);
    }

    // Fuel cost
    cout << "  Fuel cost (Naira/liter): ";
    cin >> p.fuelCost;

    // Labor cost
    cout << "  Labor cost (Naira/hour): ";
    cin >> p.laborCost;

    // Overlap
    cout << "  Overlap between passes (meters) [0.1]: ";
    p.overlap = readWithDefault(0.1);

    // Partial coverage
    cout << "\n  " << YELLOW << "PARTIAL FIELD COVERAGE" << RESET << "\n";
    cout << "  Coverage percentage (1-100) [100 = full field]: ";
    cin >> p.coveragePercent;
    while (p.coveragePercent < 1 || p.coveragePercent > 100) {
        cout << RED << "  Must be between 1 and 100. Try again: " << RESET;
        cin >> p.coveragePercent;
    }

    cout << drawLine(42, '.');
}

// ============ CALCULATION ============
Results calculate(const FieldParams &p) {
    Results r;

    // Total field area
    r.fieldArea = (p.fieldLength * p.fieldWidth) / 10000.0;

    // Covered area (partial coverage)
    r.coveredArea = r.fieldArea * (p.coveragePercent / 100.0);

    // Theoretical Field Capacity = (Width x Speed) / 10
    r.theoreticalCapacity = (p.implementWidth * p.tractorSpeed) / 10.0;

    // Effective Field Capacity
    r.effectiveCapacity = r.theoreticalCapacity * (p.fieldEfficiency / 100.0);

    // Total passes
    double effectiveWidth = p.implementWidth - p.overlap;
    r.totalPasses = ceil(p.fieldWidth / effectiveWidth);

    // Time = Covered Area / Effective Capacity
    if (r.effectiveCapacity > 0) {
        r.totalTime = r.coveredArea / r.effectiveCapacity;
    } else {
        r.totalTime = 0;
    }

    // Fuel
    r.totalFuel = p.fuelRate * r.totalTime;
    r.fuelCostTotal = r.totalFuel * p.fuelCost;

    // Labor
    r.laborCostTotal = p.laborCost * r.totalTime;

    // Total cost
    r.totalCost = r.fuelCostTotal + r.laborCostTotal;

    // Cost per hectare (total field)
    if (r.fieldArea > 0) {
        r.costPerHectare = r.totalCost / r.fieldArea;
    } else {
        r.costPerHectare = 0;
    }

    // Cost per hectare (covered area only)
    if (r.coveredArea > 0) {
        r.costPerHectareCovered = r.totalCost / r.coveredArea;
    } else {
        r.costPerHectareCovered = 0;
    }

    return r;
}

// ============ DISPLAY RESULTS ============
void displayResults(const FieldParams &p, const Results &r) {
    cout << "\n";
    drawBox(p.operationName + " - " + implements[p.implementType].name);

    cout << fixed << setprecision(2);

    // Field Data
    cout << BOLD << "\n  FIELD DATA\n" << RESET;
    cout << "  " << drawLine(40, '-');
    cout << "  Implement type:      " << CYAN << implements[p.implementType].name << RESET << "\n";
    cout << "  Field dimensions:    " << p.fieldLength << "m x " << p.fieldWidth << "m\n";
    cout << "  Total field area:    " << r.fieldArea << " hectares\n";
    if (p.coveragePercent < 100) {
        cout << "  Coverage:            " << YELLOW << p.coveragePercent << "%" << RESET
             << " (" << r.coveredArea << " ha)\n";
    }
    cout << "  Total passes:        " << (int)r.totalPasses << "\n";
    cout << drawLine(40, '-');

    // Capacity
    cout << BOLD << "\n  CAPACITY\n" << RESET;
    cout << "  " << drawLine(40, '-');
    cout << "  Theoretical capacity: " << r.theoreticalCapacity << " ha/h\n";
    cout << "  Effective capacity:   " << GREEN << r.effectiveCapacity << " ha/h" << RESET << "\n";
    cout << drawLine(40, '-');

    // Time
    cout << BOLD << "\n  TIME\n" << RESET;
    cout << "  " << drawLine(40, '-');
    int hours = (int)r.totalTime;
    int minutes = (int)((r.totalTime - hours) * 60);
    cout << "  Total time:   " << r.totalTime << " hours\n";
    cout << "  Approx:       " << hours << "h " << minutes << "m\n";
    cout << drawLine(40, '-');

    // Fuel
    cout << BOLD << "\n  FUEL\n" << RESET;
    cout << "  " << drawLine(40, '-');
    cout << "  Fuel consumed:  " << r.totalFuel << " liters\n";
    cout << "  Fuel cost:      " << RED << "N" << r.fuelCostTotal << RESET << "\n";
    cout << drawLine(40, '-');

    // Labor
    cout << BOLD << "\n  LABOR\n" << RESET;
    cout << "  " << drawLine(40, '-');
    cout << "  Labor cost:     " << RED << "N" << r.laborCostTotal << RESET << "\n";
    cout << drawLine(40, '-');

    // Summary
    cout << BOLD << "\n  TOTAL COSTS\n" << RESET;
    cout << "  " << drawLine(40, '-');
    cout << "  Total cost:       " << BOLD << RED << "N" << r.totalCost << RESET << "\n";
    cout << "  Cost per hectare: " << BOLD << YELLOW << "N" << r.costPerHectareCovered << RESET;
    if (p.coveragePercent < 100) {
        cout << " (covered area)";
    }
    cout << "\n";
    cout << drawLine(40, '-');

    cout << "\n  " << DIM << "Calculated: " << getCurrentTimestamp() << RESET << "\n";
}

// ============ COMPARISON ============
void compareOperations() {
    cout << MAGENTA << BOLD << "\n  === OPERATION A ===\n" << RESET;
    FieldParams pA;
    Results rA;
    getInput(pA);
    rA = calculate(pA);

    cout << MAGENTA << BOLD << "\n  === OPERATION B ===\n" << RESET;
    FieldParams pB;
    Results rB;
    getInput(pB);
    rB = calculate(pB);

    cout << fixed << setprecision(2);
    cout << "\n";
    drawBox("COMPARISON: A vs B");

    cout << "\n  " << left;
    cout << setw(22) << "Metric" << setw(14) << "Operation A"
         << setw(14) << "Operation B" << "Difference\n";
    cout << "  ";
    cout << drawLine(58, '-');

    cout << "  " << setw(22) << "Area (ha)"
         << setw(14) << rA.fieldArea
         << setw(14) << rB.fieldArea
         << (rB.fieldArea - rA.fieldArea) << "\n";

    cout << "  " << setw(22) << "Eff. cap (ha/h)"
         << setw(14) << rA.effectiveCapacity
         << setw(14) << rB.effectiveCapacity
         << (rB.effectiveCapacity - rA.effectiveCapacity) << "\n";

    cout << "  " << setw(22) << "Time (hours)"
         << setw(14) << rA.totalTime
         << setw(14) << rB.totalTime
         << (rB.totalTime - rA.totalTime) << "\n";

    cout << "  " << setw(22) << "Fuel (liters)"
         << setw(14) << rA.totalFuel
         << setw(14) << rB.totalFuel
         << (rB.totalFuel - rA.totalFuel) << "\n";

    cout << "  " << setw(22) << "Total cost (N)"
         << setw(14) << rA.totalCost
         << setw(14) << rB.totalCost
         << (rB.totalCost - rA.totalCost) << "\n";

    cout << "  " << setw(22) << "Cost/ha (N)"
         << setw(14) << rA.costPerHectareCovered
         << setw(14) << rB.costPerHectareCovered
         << (rB.costPerHectareCovered - rA.costPerHectareCovered) << "\n";

    // Recommendation
    cout << "\n  " << BOLD << "RECOMMENDATION" << RESET << "\n";
    cout << "  ";
    cout << drawLine(40, '-');
    if (rA.costPerHectareCovered < rB.costPerHectareCovered) {
        cout << GREEN << "  Operation A is cheaper by N"
             << (rB.costPerHectareCovered - rA.costPerHectareCovered)
             << " per hectare" << RESET << "\n";
    } else if (rB.costPerHectareCovered < rA.costPerHectareCovered) {
        cout << GREEN << "  Operation B is cheaper by N"
             << (rA.costPerHectareCovered - rB.costPerHectareCovered)
             << " per hectare" << RESET << "\n";
    } else {
        cout << YELLOW << "  Both operations cost the same per hectare." << RESET << "\n";
    }
    cout << drawLine(40, '-');
}

// ============ SAVE / LOAD ============
void saveOperation(const FieldParams &p, const Results &r) {
    ofstream file("tractor_operations.dat", ios::app);
    if (!file) {
        cout << RED << "  Error: Could not open save file." << RESET << "\n";
        return;
    }

    file << "=== OPERATION ===\n";
    file << p.operationName << "\n";
    file << p.implementType << "\n";
    file << p.fieldLength << "\n";
    file << p.fieldWidth << "\n";
    file << p.implementWidth << "\n";
    file << p.tractorSpeed << "\n";
    file << p.fieldEfficiency << "\n";
    file << p.fuelRate << "\n";
    file << p.fuelCost << "\n";
    file << p.laborCost << "\n";
    file << p.overlap << "\n";
    file << p.coveragePercent << "\n";
    // Results
    file << r.fieldArea << "\n";
    file << r.coveredArea << "\n";
    file << r.theoreticalCapacity << "\n";
    file << r.effectiveCapacity << "\n";
    file << r.totalTime << "\n";
    file << r.totalPasses << "\n";
    file << r.totalFuel << "\n";
    file << r.fuelCostTotal << "\n";
    file << r.laborCostTotal << "\n";
    file << r.totalCost << "\n";
    file << r.costPerHectareCovered << "\n";
    file << getCurrentTimestamp() << "\n";
    file << "=== END ===\n";

    file.close();
    cout << GREEN << BOLD << "\n  Saved successfully!" << RESET << "\n";
}

struct SavedOp {
    FieldParams params;
    Results results;
    string savedAt;
};

vector<SavedOp> loadAllSaved() {
    vector<SavedOp> ops;
    ifstream file("tractor_operations.dat");
    if (!file) return ops;

    string line;
    while (getline(file, line)) {
        if (line == "=== OPERATION ===") {
            SavedOp op;

            getline(file, op.params.operationName);
            file >> op.params.implementType;
            file >> op.params.fieldLength;
            file >> op.params.fieldWidth;
            file >> op.params.implementWidth;
            file >> op.params.tractorSpeed;
            file >> op.params.fieldEfficiency;
            file >> op.params.fuelRate;
            file >> op.params.fuelCost;
            file >> op.params.laborCost;
            file >> op.params.overlap;
            file >> op.params.coveragePercent;
            file >> op.results.fieldArea;
            file >> op.results.coveredArea;
            file >> op.results.theoreticalCapacity;
            file >> op.results.effectiveCapacity;
            file >> op.results.totalTime;
            file >> op.results.totalPasses;
            file >> op.results.totalFuel;
            file >> op.results.fuelCostTotal;
            file >> op.results.laborCostTotal;
            file >> op.results.totalCost;
            file >> op.results.costPerHectareCovered;
            file.ignore();
            getline(file, op.savedAt);

            getline(file, line); // === END ===

            ops.push_back(op);
        }
    }
    file.close();
    return ops;
}

void viewSaved() {
    vector<SavedOp> ops = loadAllSaved();

    if (ops.empty()) {
        cout << YELLOW << "\n  No saved operations found." << RESET << "\n";
        return;
    }

    cout << "\n";
    drawBox("SAVED OPERATIONS (" + to_string(ops.size()) + ")");

    cout << fixed << setprecision(2);
    cout << "\n  " << left;
    cout << setw(5) << "#" << setw(25) << "Name"
         << setw(16) << "Implement" << setw(10) << "Area"
         << setw(12) << "Total Cost" << "Saved\n";
    cout << "  ";
    cout << drawLine(78, '-');

    for (size_t i = 0; i < ops.size(); i++) {
        string impName = implements[ops[i].params.implementType].name;
        if (impName.length() > 14) impName = impName.substr(0, 14);

        cout << "  " << CYAN << setw(3) << (i + 1) << RESET << " "
             << setw(25) << ops[i].params.operationName.substr(0, 24)
             << setw(16) << impName
             << setw(10) << ops[i].results.coveredArea
             << "N" << setw(11) << ops[i].results.totalCost
             << DIM << ops[i].savedAt.substr(0, 19) << RESET << "\n";
    }
    cout << drawLine(78, '-');

    // Load specific one
    cout << "\n  Enter number to view details (0 to skip): ";
    int sel;
    cin >> sel;

    if (sel > 0 && sel <= (int)ops.size()) {
        displayResults(ops[sel - 1].params, ops[sel - 1].results);
        cout << DIM << "\n  Saved at: " << ops[sel - 1].savedAt << RESET << "\n";
    }
}

void deleteSaved() {
    vector<SavedOp> ops = loadAllSaved();

    if (ops.empty()) {
        cout << YELLOW << "\n  No saved operations to delete." << RESET << "\n";
        return;
    }

    // Show list
    cout << "\n";
    drawBox("DELETE OPERATION");
    cout << "\n  " << left << setw(5) << "#" << setw(30) << "Name" << "Saved\n";
    cout << "  ";
    cout << drawLine(58, '-');

    for (size_t i = 0; i < ops.size(); i++) {
        cout << "  " << CYAN << setw(3) << (i + 1) << RESET << " "
             << setw(30) << ops[i].params.operationName.substr(0, 29)
             << DIM << ops[i].savedAt.substr(0, 19) << RESET << "\n";
    }
    cout << drawLine(58, '-');

    cout << "\n  Enter number to delete (0 to cancel): ";
    int sel;
    cin >> sel;

    if (sel <= 0 || sel > (int)ops.size()) {
        cout << DIM << "  Cancelled." << RESET << "\n";
        return;
    }

    // Remove the selected one and rewrite file
    ops.erase(ops.begin() + (sel - 1));

    ofstream file("tractor_operations.dat", ios::trunc);
    if (!file) {
        cout << RED << "  Error: Could not update file." << RESET << "\n";
        return;
    }

    for (size_t i = 0; i < ops.size(); i++) {
        file << "=== OPERATION ===\n";
        file << ops[i].params.operationName << "\n";
        file << ops[i].params.implementType << "\n";
        file << ops[i].params.fieldLength << "\n";
        file << ops[i].params.fieldWidth << "\n";
        file << ops[i].params.implementWidth << "\n";
        file << ops[i].params.tractorSpeed << "\n";
        file << ops[i].params.fieldEfficiency << "\n";
        file << ops[i].params.fuelRate << "\n";
        file << ops[i].params.fuelCost << "\n";
        file << ops[i].params.laborCost << "\n";
        file << ops[i].params.overlap << "\n";
        file << ops[i].params.coveragePercent << "\n";
        file << ops[i].results.fieldArea << "\n";
        file << ops[i].results.coveredArea << "\n";
        file << ops[i].results.theoreticalCapacity << "\n";
        file << ops[i].results.effectiveCapacity << "\n";
        file << ops[i].results.totalTime << "\n";
        file << ops[i].results.totalPasses << "\n";
        file << ops[i].results.totalFuel << "\n";
        file << ops[i].results.fuelCostTotal << "\n";
        file << ops[i].results.laborCostTotal << "\n";
        file << ops[i].results.totalCost << "\n";
        file << ops[i].results.costPerHectareCovered << "\n";
        file << ops[i].savedAt << "\n";
        file << "=== END ===\n";
    }
    file.close();

    cout << GREEN << BOLD << "  Deleted successfully!" << RESET << "\n";
}

// ============ MAIN ============
int main() {
    int choice;

    // Ensure we have a fresh operation to save
    FieldParams lastParams;
    Results lastResults;
    bool hasLastOp = false;

    do {
        printHeader();
        displayMenu();
        cout << "\n  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                getInput(lastParams);
                lastResults = calculate(lastParams);
                displayResults(lastParams, lastResults);
                hasLastOp = true;
                pressEnter();
                break;
            }
            case 2:
                compareOperations();
                pressEnter();
                break;
            case 3: {
                if (!hasLastOp) {
                    cout << YELLOW << "\n  No operation to save. Run a calculation first." << RESET << "\n";
                } else {
                    saveOperation(lastParams, lastResults);
                }
                pressEnter();
                break;
            }
            case 4: {
                vector<SavedOp> ops = loadAllSaved();
                if (ops.empty()) {
                    cout << YELLOW << "\n  No saved operations found." << RESET << "\n";
                } else {
                    cout << "\n  Saved operations:\n\n";
                    for (size_t i = 0; i < ops.size(); i++) {
                        cout << "  " << (i + 1) << ". " << ops[i].params.operationName
                             << " (" << implements[ops[i].params.implementType].name << ")\n";
                    }
                    cout << "\n  Load which one (0 to cancel): ";
                    int sel;
                    cin >> sel;
                    if (sel > 0 && sel <= (int)ops.size()) {
                        lastParams = ops[sel - 1].params;
                        lastResults = ops[sel - 1].results;
                        hasLastOp = true;
                        cout << GREEN << "\n  Loaded: " << lastParams.operationName << RESET << "\n";
                        displayResults(lastParams, lastResults);
                    }
                }
                pressEnter();
                break;
            }
            case 5:
                viewSaved();
                pressEnter();
                break;
            case 6:
                deleteSaved();
                pressEnter();
                break;
            case 7:
                cout << GREEN << BOLD << "\n  Goodbye! Stay sharp out there.\n" << RESET;
                return 0;
            default:
                cout << RED << "  Invalid choice." << RESET << "\n";
        }
    } while (choice != 7);

    return 0;
}
