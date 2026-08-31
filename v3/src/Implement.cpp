#include "Implement.h"
#include <stdexcept>

ImplementRegistry& ImplementRegistry::instance() {
    static ImplementRegistry reg;
    return reg;
}

ImplementRegistry::ImplementRegistry() {
    registry = {
        {ImplementType::MOLDBOARD_PLOW,    "Moldboard Plow",      1.2, 5.0, 80, 12.0},
        {ImplementType::DISC_HARROW,       "Disc Harrow",         2.5, 7.0, 85,  9.0},
        {ImplementType::ROTARY_TILLER,     "Rotary Tiller",       1.5, 4.5, 78, 10.0},
        {ImplementType::PLANTER_SEEDER,    "Planter / Seeder",    3.0, 6.0, 70,  8.0},
        {ImplementType::BOOM_SPRAYER,      "Boom Sprayer",        8.0, 8.0, 65,  6.0},
        {ImplementType::FERTILIZER_SPREADER, "Fertilizer Spreader", 6.0, 7.0, 72, 6.5},
        {ImplementType::RIDGER,            "Ridger",              1.0, 4.0, 82, 11.0},
        {ImplementType::CULTIVATOR,        "Cultivator",          2.0, 6.5, 80,  8.5},
        {ImplementType::BALER,             "Baler",               2.4, 8.0, 75,  7.0},
        {ImplementType::CUSTOM,            "Custom",              0.0, 0.0,  0,  0.0}
    };
}

const ImplementSpec& ImplementRegistry::get(ImplementType type) const {
    int idx = static_cast<int>(type);
    if (idx < 0 || idx >= static_cast<int>(registry.size()))
        throw std::out_of_range("Invalid implement type");
    return registry[idx];
}

const std::vector<ImplementSpec>& ImplementRegistry::all() const {
    return registry;
}

int ImplementRegistry::count() const {
    return static_cast<int>(registry.size());
}

std::string ImplementRegistry::name(ImplementType type) const {
    return get(type).name;
}
