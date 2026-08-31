#ifndef CALCULATOR_H
#define CALCULATOR_H

#include "Field.h"
#include "Implement.h"
#include <string>

struct OperationInput {
    std::string name;
    ImplementType implementType;
    double fieldLength;
    double fieldWidth;
    double implementWidth;
    double tractorSpeed;
    double fieldEfficiency;
    double fuelRate;
    double fuelCostPerLiter;
    double laborCostPerHour;
    double overlapMeters;
    double coveragePercent;
};

struct OperationResult {
    double fieldAreaHa;
    double coveredAreaHa;
    double theoreticalCapacity;
    double effectiveCapacity;
    double totalHours;
    int totalPasses;
    double totalFuelLiters;
    double fuelCost;
    double laborCost;
    double totalCost;
    double costPerHectare;
    double costPerHectareCovered;
};

class Calculator {
public:
    static OperationResult compute(const OperationInput& input);
    static void printResult(const OperationInput& input, const OperationResult& result);
    static void printComparison(const OperationInput& a, const OperationResult& ra,
                                 const OperationInput& b, const OperationResult& rb);
};

#endif
