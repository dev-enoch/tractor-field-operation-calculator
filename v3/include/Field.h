#ifndef FIELD_H
#define FIELD_H

#include <string>

class Field {
private:
    double lengthM;
    double widthM;

public:
    Field(double length = 0, double width = 0);

    double areaHectares() const;
    double areaSquareMeters() const;
    double getLength() const;
    double getWidth() const;

    void setDimensions(double length, double width);
    std::string description() const;
};

#endif
