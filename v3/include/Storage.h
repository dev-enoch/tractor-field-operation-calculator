#ifndef STORAGE_H
#define STORAGE_H

#include "Calculator.h"
#include <string>
#include <vector>

struct SavedRecord {
    OperationInput input;
    OperationResult result;
    std::string timestamp;
};

class Storage {
public:
    explicit Storage(const std::string& filepath = "tractor_operations.dat");

    bool save(const OperationInput& input, const OperationResult& result);
    bool loadAll(std::vector<SavedRecord>& out) const;
    bool deleteAt(int index);
    int count() const;
    void setFilepath(const std::string& path);

private:
    std::string filepath;
    bool writeAll(const std::vector<SavedRecord>& records) const;
    std::string currentTime() const;
};

#endif
