//
// Created by elean on 29/11/2026.
//

#include "../include/TelemetryItem.h"

#include <iostream>
#include <ostream>
#include <stdexcept>

TelemetryItem::TelemetryItem(std::string& sensorID, double value, double time) : sensorID(sensorID), timestamp(timestamp), value(value) {
    //std::cout<<"id: "<<sensorID<<" value: "<<value<<" timestamp: "<<timestamp<<std::endl;
    if (sensorID.empty() || timestamp < 0.0) {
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
