//
// Created by elean on 29/11/2026.
//

#include "../include/TelemReader.h"

#include <fstream>
#include <iostream>
#include <ranges>
#include <sstream>

TelemetryItem TelemReader::processLine(std::string line) {
    //split a line based on comma, make item
    std::stringstream stream;

    int i = 0;
    std::string part;
    std::string arrayString[3];
    while (getline(stream, part, ',')) {

        arrayString[i] = part;
    }

    TelemetryItem item =TelemetryItem(arrayString[0], stod(arrayString[1]), stod(arrayString[2]));
    return item;

}

std::vector<std::string> TelemReader::processLines() {
    std::vector<std::string> lines;
    std::ifstream f(fileName);

    if (!f.good()) {
        std::cerr << "Error opening file " << fileName << std::endl;
    }

    while (!f.eof()) {
        std::string line;
        std::getline(f, line);
        lines.push_back(line);
    }

    return lines;

}

TelemReader::TelemReader(std::string fileName): fileName(fileName) {
}

void TelemReader::processFile() {
    std::vector<std::string> lines = processLines();

    for (auto line : lines) {
        TelemetryItem item = processLine(line);
        telemetryItems.push_back(item);
    }
}

std::string TelemReader::getFileName() {
    return fileName;
}

std::vector<TelemetryItem> TelemReader::getTelemetryItems() {
    return telemetryItems;
}


