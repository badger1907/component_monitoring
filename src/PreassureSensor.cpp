//
// Created by elean on 28/11/2026.
//


#include "../include/PreassureSensor.h"


#include <cmath>
#include <iostream>
#include <stdexcept>

PreassureSensor::PreassureSensor(
const std::string& sensorID,
const std::string& componentID,
const std::string& description,
double lowThreshold,
double highThreshold
)
: Sensor(sensorID,componentID,description,lowThreshold,highThreshold)
{

}





std::string PreassureSensor::asString() const {
    std::string line1 = "PreassureSensor";
    std::string line2 = "sensorID: "+sensorID + "\n";
    std::string line3 = "componentID: "+componentID + "\n";
    std::string line4 = "description: "+description + "\n";
    std::string line5 = "lowThreshold: "+std::to_string(lowThreshold) + "\n";
    std::string line6 = "highThreshold: "+std::to_string(highThreshold) + "\n";
    return line1+line2+line3+line4;
}

//additonal leeway due to type of sensor
StateLevel PreassureSensor::checkLevel(double value) const {
    StateLevel newLevel = StateLevel::NORMAL;
    if (value && std::isfinite(value)) {
        if (value < lowThreshold-10) {
            newLevel = StateLevel::WARNING;

        }
        if (value > highThreshold+10) {
            newLevel = StateLevel::WARNING;

        }
    }
    return newLevel;
}
