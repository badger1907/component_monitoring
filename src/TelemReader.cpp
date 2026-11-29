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
    std::stringstream stream(line);

    int i = 0;
    std::string part;
    std::string arrayString[3];

    while (std::getline(stream, part, ',') && i < 3) {

        arrayString[i] = part;
        i++;
    }

    if (i != 3) {
        throw std::invalid_argument("Invalid telemetry row: " + line);
    }

    TelemetryItem item =TelemetryItem(
        arrayString[0],
        std::stod(arrayString[1]),
        std::stod(arrayString[2])
        );

    //std::cout<<"item found"<< std::endl;

    return item;

}

std::vector<std::string> TelemReader::processLines() {
    std::vector<std::string> lines;
    std::ifstream f(fileName);

    if (!f.is_open()) {
        std::cerr << "Error opening file " << fileName << std::endl;
    }

    std::string line;

    while (std::getline(f, line)) {
        if (line.empty()) {

            continue;
        }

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
        //std::cout<<"line processed"<<line<< std::endl;
        telemetryItems.push_back(item);
    }
}

std::string TelemReader::getFileName() {
    return fileName;
}

std::vector<TelemetryItem> TelemReader::getTelemetryItems() {
    return telemetryItems;
}

void TelemReader::clearTelemetryItems() {
    telemetryItems.clear();
}


