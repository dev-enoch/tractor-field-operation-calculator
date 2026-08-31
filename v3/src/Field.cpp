#include "Field.h"
#include <sstream>
#include <iomanip>

Field::Field(double length, double width)
    : lengthM(length), widthM(width) {}

double Field::areaHectares() const {
    return (lengthM * widthM) / 10000.0;
}

double Field::areaSquareMeters() const {
    return lengthM * widthM;
}

double Field::getLength() const { return lengthM; }
double Field::getWidth() const { return widthM; }

void Field::setDimensions(double length, double width) {
    lengthM = length;
    widthM = width;
}

std::string Field::description() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << lengthM << "m x " << widthM << "m";
    return oss.str();
}
