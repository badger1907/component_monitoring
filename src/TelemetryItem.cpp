//
// Created by elean on 29/11/2026.
//

#include "../include/TelemetryItem.h"

#include <stdexcept>

TelemetryItem::TelemetryItem(std::string& sensorID, double timestamp, double value) : sensorID(sensorID), timestamp(timestamp), value(value) {
    if (sensorID.empty() || timestamp <= 0.0) {
        throw std::invalid_argument("camnnot have no sensor or a negative timestamp");
    }
}

std::string TelemetryItem::getSensorID() {
    return sensorID;
}

double TelemetryItem::getValue() const {
    return value;
}

double TelemetryItem::getTimestamp() const {
    return timestamp;
}
