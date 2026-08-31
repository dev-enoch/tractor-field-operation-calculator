#ifndef CLI_H
#define CLI_H

#include "Calculator.h"
#include "Storage.h"
#include <string>

class CLI {
public:
    void run();

private:
    Storage storage;
    OperationInput lastInput;
    OperationResult lastResult;
    bool hasLastOperation;

    void showHeader();
    void showMenu();
    void handleSingleOperation();
    void handleCompare();
    void handleSave();
    void handleLoad();
    void handleViewAll();
    void handleDelete();
    OperationInput promptInput(const std::string& label);
    void pressEnter();

    static void clearScreen();
    static std::string drawLine(int width, char c = '-');
    static void drawBox(const std::string& title);
    static double readDouble(const std::string& prompt, double min = 0);
    static double readWithDefault(const std::string& prompt, double defaultVal);
    static std::string readString(const std::string& prompt);
    static ImplementType selectImplement();
};

#endif
