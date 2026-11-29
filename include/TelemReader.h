//
// Created by elean on 29/11/2026.
//

#pragma once
#include <string>
#include <vector>

#include "TelemetryItem.h"


class TelemReader {
private:
    std::string fileName;
    std::vector<TelemetryItem> telemetryItems;



public:
    TelemReader(std::string fileName);
    ~TelemReader() = default;

    void processFile();

    TelemetryItem processLine(std::string line);
    std::vector<std::string> processLines();


    std::string getFileName();
    std::vector<TelemetryItem> getTelemetryItems();

    void clearTelemetryItems();
};



