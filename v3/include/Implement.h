#ifndef IMPLEMENT_H
#define IMPLEMENT_H

#include <string>
#include <vector>

enum class ImplementType {
    MOLDBOARD_PLOW = 0,
    DISC_HARROW,
    ROTARY_TILLER,
    PLANTER_SEEDER,
    BOOM_SPRAYER,
    FERTILIZER_SPREADER,
    RIDGER,
    CULTIVATOR,
    BALER,
    CUSTOM,
    COUNT
};

struct ImplementSpec {
    ImplementType type;
    std::string name;
    double defaultWidth;
    double defaultSpeed;
    double defaultEfficiency;
    double defaultFuelRate;
};

class ImplementRegistry {
public:
    static ImplementRegistry& instance();
    const ImplementSpec& get(ImplementType type) const;
    const std::vector<ImplementSpec>& all() const;
    int count() const;
    std::string name(ImplementType type) const;

private:
    ImplementRegistry();
    std::vector<ImplementSpec> registry;
};

#endif
