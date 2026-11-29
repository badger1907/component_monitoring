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

    TelemetryItem processLine(std::string line);
    std::string getLines();

public:
    TelemReader(std::string fileName);
    ~TelemReader() = default;

    void processFile();

    std::string getFileName();
    std::vector<TelemetryItem> getTelemetryItems();
};



