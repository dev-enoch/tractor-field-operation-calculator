/*
 * Tractor Field Operation Calculator
 * Computer Engineering - UniMaid
 *
 * Calculates field capacity, operation time, fuel consumption,
 * and labor requirements for tractor-implement operations.
 */

#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
using namespace std;

// Struct to hold field operation parameters
struct FieldParams {
    double fieldLength;      // meters
    double fieldWidth;       // meters
    double implementWidth;   // meters
    double tractorSpeed;     // km/h
    double fieldEfficiency;  // percentage (50-95)
    double fuelRate;         // liters/hour
    double fuelCost;         // Naira per liter
    double laborCost;        // Naira per hour
    double overlap;          // meters (overlap between passes)
};

// Struct to hold calculation results
struct Results {
    double fieldArea;            // hectares
    double theoreticalCapacity;  // ha/h
    double effectiveCapacity;    // ha/h
    double totalTime;            // hours
    double totalPasses;          // number
    double totalFuel;            // liters
    double fuelCostTotal;        // Naira
    double laborCostTotal;       // Naira
    double totalCost;            // Naira
    double costPerHectare;       // Naira/ha
};

// Function prototypes
void displayMenu();
void getInput(FieldParams &p);
Results calculate(const FieldParams &p);
void displayResults(const FieldParams &p, const Results &r);
void compareOperations();

int main() {
    int choice;

    cout << "========================================" << endl;
    cout << "   TRACTOR FIELD OPERATION CALCULATOR   " << endl;
    cout << "========================================" << endl;

    do {
        displayMenu();
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                FieldParams p;
                Results r;
                getInput(p);
                r = calculate(p);
                displayResults(p, r);
                break;
            }
            case 2:
                compareOperations();
                break;
            case 3:
                cout << "\nExiting program. Stay sharp out there.\n";
                return 0;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 3);

    return 0;
}

void displayMenu() {
    cout << "\n--- MAIN MENU ---\n";
    cout << "1. Single Field Operation\n";
    cout << "2. Compare Two Operations\n";
    cout << "3. Exit\n";
}

void getInput(FieldParams &p) {
    cout << "\n--- FIELD PARAMETERS ---\n";

    cout << "Field length (meters): ";
    cin >> p.fieldLength;

    cout << "Field width (meters): ";
    cin >> p.fieldWidth;

    cout << "Implement width (meters): ";
    cin >> p.implementWidth;

    cout << "Tractor speed (km/h): ";
    cin >> p.tractorSpeed;

    cout << "Field efficiency (%): ";
    cin >> p.fieldEfficiency;

    cout << "Fuel consumption rate (liters/hour): ";
    cin >> p.fuelRate;

    cout << "Fuel cost (Naira/liter): ";
    cin >> p.fuelCost;

    cout << "Labor cost (Naira/hour): ";
    cin >> p.laborCost;

    cout << "Overlap between passes (meters): ";
    cin >> p.overlap;
}

Results calculate(const FieldParams &p) {
    Results r;

    // Field area in hectares (1 ha = 10,000 m2)
    r.fieldArea = (p.fieldLength * p.fieldWidth) / 10000.0;

    // Theoretical Field Capacity = (Width x Speed) / 10
    // Result in hectares/hour
    r.theoreticalCapacity = (p.implementWidth * p.tractorSpeed) / 10.0;

    // Effective Field Capacity = TFC x (efficiency / 100)
    r.effectiveCapacity = r.theoreticalCapacity * (p.fieldEfficiency / 100.0);

    // Total passes needed (accounting for overlap)
    double effectiveWidth = p.implementWidth - p.overlap;
    r.totalPasses = ceil(p.fieldWidth / effectiveWidth);

    // Total time = Area / Effective Capacity
    if (r.effectiveCapacity > 0) {
        r.totalTime = r.fieldArea / r.effectiveCapacity;
    } else {
        r.totalTime = 0;
    }

    // Fuel calculations
    r.totalFuel = p.fuelRate * r.totalTime;
    r.fuelCostTotal = r.totalFuel * p.fuelCost;

    // Labor calculations
    r.laborCostTotal = p.laborCost * r.totalTime;

    // Total cost and cost per hectare
    r.totalCost = r.fuelCostTotal + r.laborCostTotal;
    if (r.fieldArea > 0) {
        r.costPerHectare = r.totalCost / r.fieldArea;
    } else {
        r.costPerHectare = 0;
    }

    return r;
}

void displayResults(const FieldParams &p, const Results &r) {
    cout << fixed << setprecision(2);
    cout << "\n========================================" << endl;
    cout << "         OPERATION RESULTS              " << endl;
    cout << "========================================" << endl;

    cout << "\n--- FIELD DATA ---\n";
    cout << "Field area: " << r.fieldArea << " hectares" << endl;
    cout << "Total passes required: " << (int)r.totalPasses << endl;

    cout << "\n--- CAPACITY ---\n";
    cout << "Theoretical field capacity: " << r.theoreticalCapacity << " ha/h" << endl;
    cout << "Effective field capacity: " << r.effectiveCapacity << " ha/h" << endl;

    cout << "\n--- TIME ---\n";
    cout << "Total operation time: " << r.totalTime << " hours" << endl;
    cout << "That is approx " << (int)(r.totalTime * 60) << " minutes" << endl;

    cout << "\n--- FUEL ---\n";
    cout << "Total fuel consumed: " << r.totalFuel << " liters" << endl;
    cout << "Fuel cost: N" << r.fuelCostTotal << endl;

    cout << "\n--- LABOR ---\n";
    cout << "Labor cost: N" << r.laborCostTotal << endl;

    cout << "\n--- TOTAL COSTS ---\n";
    cout << "Total operation cost: N" << r.totalCost << endl;
    cout << "Cost per hectare: N" << r.costPerHectare << endl;
    cout << "========================================\n";
}

void compareOperations() {
    cout << "\n--- OPERATION A ---\n";
    FieldParams pA;
    Results rA;
    getInput(pA);
    rA = calculate(pA);

    cout << "\n--- OPERATION B ---\n";
    FieldParams pB;
    Results rB;
    getInput(pB);
    rB = calculate(pB);

    cout << fixed << setprecision(2);
    cout << "\n========================================" << endl;
    cout << "       COMPARISON: A vs B              " << endl;
    cout << "========================================" << endl;

    cout << "\nMetric              Op A          Op B          Diff" << endl;
    cout << "----------------------------------------------------" << endl;
    cout << "Area (ha)       " << setw(10) << rA.fieldArea
         << setw(14) << rB.fieldArea
         << setw(14) << (rB.fieldArea - rA.fieldArea) << endl;
    cout << "Eff. cap (ha/h) " << setw(10) << rA.effectiveCapacity
         << setw(14) << rB.effectiveCapacity
         << setw(14) << (rB.effectiveCapacity - rA.effectiveCapacity) << endl;
    cout << "Time (hours)    " << setw(10) << rA.totalTime
         << setw(14) << rB.totalTime
         << setw(14) << (rB.totalTime - rA.totalTime) << endl;
    cout << "Fuel (liters)   " << setw(10) << rA.totalFuel
         << setw(14) << rB.totalFuel
         << setw(14) << (rB.totalFuel - rA.totalFuel) << endl;
    cout << "Total cost (N)  " << setw(10) << rA.totalCost
         << setw(14) << rB.totalCost
         << setw(14) << (rB.totalCost - rA.totalCost) << endl;
    cout << "Cost/ha (N)     " << setw(10) << rA.costPerHectare
         << setw(14) << rB.costPerHectare
         << setw(14) << (rB.costPerHectare - rA.costPerHectare) << endl;

    // Recommendation
    cout << "\n--- RECOMMENDATION ---\n";
    if (rA.costPerHectare < rB.costPerHectare) {
        cout << "Operation A is cheaper per hectare by N"
             << (rB.costPerHectare - rA.costPerHectare) << endl;
    } else if (rB.costPerHectare < rA.costPerHectare) {
        cout << "Operation B is cheaper per hectare by N"
             << (rA.costPerHectare - rB.costPerHectare) << endl;
    } else {
        cout << "Both operations cost the same per hectare." << endl;
    }
    cout << "========================================\n";
}
