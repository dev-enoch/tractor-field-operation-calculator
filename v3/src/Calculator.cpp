#include "Calculator.h"
#include "Implement.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <ctime>

OperationResult Calculator::compute(const OperationInput& input) {
    OperationResult r;

    Field field(input.fieldLength, input.fieldWidth);
    r.fieldAreaHa = field.areaHectares();
    r.coveredAreaHa = r.fieldAreaHa * (input.coveragePercent / 100.0);

    r.theoreticalCapacity = (input.implementWidth * input.tractorSpeed) / 10.0;
    r.effectiveCapacity = r.theoreticalCapacity * (input.fieldEfficiency / 100.0);

    double effectiveWidth = input.implementWidth - input.overlapMeters;
    if (effectiveWidth <= 0) effectiveWidth = input.implementWidth;
    r.totalPasses = static_cast<int>(std::ceil(input.fieldWidth / effectiveWidth));

    r.totalHours = (r.effectiveCapacity > 0)
        ? r.coveredAreaHa / r.effectiveCapacity : 0;

    r.totalFuelLiters = input.fuelRate * r.totalHours;
    r.fuelCost = r.totalFuelLiters * input.fuelCostPerLiter;
    r.laborCost = input.laborCostPerHour * r.totalHours;
    r.totalCost = r.fuelCost + r.laborCost;

    r.costPerHectare = (r.fieldAreaHa > 0)
        ? r.totalCost / r.fieldAreaHa : 0;
    r.costPerHectareCovered = (r.coveredAreaHa > 0)
        ? r.totalCost / r.coveredAreaHa : 0;

    return r;
}

static void printSection(const std::string& title) {
    std::cout << "\n\033[1m  " << title << "\033[0m\n";
    std::cout << "  ----------------------------------------\n";
}

static std::string timestamp() {
    time_t now = std::time(nullptr);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    return std::string(buf);
}

void Calculator::printResult(const OperationInput& input, const OperationResult& r) {
    const auto& reg = ImplementRegistry::instance();

    std::cout << "\n\033[36m+\033[0m----------------------------------------\033[36m+\033[0m\n";
    std::cout << "\033[36m|\033[0m  \033[1m" << input.name
              << " - " << reg.name(input.implementType) << "\033[0m\n";
    std::cout << "\033[36m+\033[0m----------------------------------------\033[36m+\033[0m\n";

    std::cout << std::fixed << std::setprecision(2);

    printSection("FIELD DATA");
    std::cout << "  Implement:      " << "\033[36m" << reg.name(input.implementType) << "\033[0m\n";
    std::cout << "  Dimensions:     " << input.fieldLength << "m x " << input.fieldWidth << "m\n";
    std::cout << "  Total area:     " << r.fieldAreaHa << " hectares\n";
    if (input.coveragePercent < 100) {
        std::cout << "  Coverage:       \033[33m" << input.coveragePercent
                  << "%\033[0m (" << r.coveredAreaHa << " ha)\n";
    }
    std::cout << "  Passes:         " << r.totalPasses << "\n";

    printSection("CAPACITY");
    std::cout << "  Theoretical:    " << r.theoreticalCapacity << " ha/h\n";
    std::cout << "  Effective:      \033[32m" << r.effectiveCapacity << " ha/h\033[0m\n";

    printSection("TIME");
    int h = static_cast<int>(r.totalHours);
    int m = static_cast<int>((r.totalHours - h) * 60);
    std::cout << "  Total:          " << r.totalHours << " hours (" << h << "h " << m << "m)\n";

    printSection("FUEL");
    std::cout << "  Consumed:       " << r.totalFuelLiters << " liters\n";
    std::cout << "  Cost:           \033[31mN" << r.fuelCost << "\033[0m\n";

    printSection("LABOR");
    std::cout << "  Cost:           \033[31mN" << r.laborCost << "\033[0m\n";

    printSection("TOTAL COSTS");
    std::cout << "  Grand total:    \033[1m\033[31mN" << r.totalCost << "\033[0m\n";
    std::cout << "  Cost per ha:    \033[1m\033[33mN" << r.costPerHectareCovered << "\033[0m";
    if (input.coveragePercent < 100) std::cout << " (covered)";
    std::cout << "\n  ----------------------------------------\n";
    std::cout << "\n  \033[2mCalculated: " << timestamp() << "\033[0m\n";
}

void Calculator::printComparison(const OperationInput& /*a*/, const OperationResult& ra,
                                   const OperationInput& /*b*/, const OperationResult& rb) {
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\n\033[36m+\033[0m------------------------------------------\033[36m+\033[0m\n";
    std::cout << "\033[36m|\033[0m  \033[1mCOMPARISON: A vs B\033[0m\n";
    std::cout << "\033[36m+\033[0m------------------------------------------\033[36m+\033[0m\n";

    std::cout << "\n  " << std::left
              << std::setw(20) << "Metric"
              << std::setw(14) << "Operation A"
              << std::setw(14) << "Operation B"
              << "Difference\n";
    std::cout << "  " << std::string(58, '-') << "\n";

    auto row = [](const std::string& label, double va, double vb) {
        std::cout << "  " << std::left << std::setw(20) << label
                  << std::setw(14) << va
                  << std::setw(14) << vb
                  << (vb - va) << "\n";
    };

    row("Area (ha)",       ra.fieldAreaHa,          rb.fieldAreaHa);
    row("Eff cap (ha/h)",   ra.effectiveCapacity,    rb.effectiveCapacity);
    row("Time (hours)",     ra.totalHours,            rb.totalHours);
    row("Fuel (liters)",    ra.totalFuelLiters,       rb.totalFuelLiters);
    row("Total cost (N)",   ra.totalCost,             rb.totalCost);
    row("Cost/ha (N)",      ra.costPerHectareCovered, rb.costPerHectareCovered);

    std::cout << "\n  \033[1mRECOMMENDATION\033[0m\n  " << std::string(40, '-') << "\n";
    if (ra.costPerHectareCovered < rb.costPerHectareCovered) {
        std::cout << "  \033[32mOp A cheaper by N"
                  << (rb.costPerHectareCovered - ra.costPerHectareCovered)
                  << "/ha\033[0m\n";
    } else if (rb.costPerHectareCovered < ra.costPerHectareCovered) {
        std::cout << "  \033[32mOp B cheaper by N"
                  << (ra.costPerHectareCovered - rb.costPerHectareCovered)
                  << "/ha\033[0m\n";
    } else {
        std::cout << "  \033[33mBoth cost the same per hectare.\033[0m\n";
    }
    std::cout << "  " << std::string(40, '-') << "\n";
}
