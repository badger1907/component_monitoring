//
// Created by elean on 28/11/2026.
//

#include "../include/TempSensor.h"


#include <stdexcept>

TempSensor::TempSensor(
const std::string& sensorID,
const std::string& componentID,
const std::string& description,
double lowThreshold,
double highThreshold
)
: Sensor(sensorID,componentID,description,lowThreshold,highThreshold)
{

}

TempSensor::TempSensor(
const std::string& sensorID,
const std::string& componentID,
const std::string& description
)
: Sensor(sensorID,componentID,description,0,100)
{

}

StateLevel TempSensor::checkLevel(double value) const {
    return evaluateReading(value);
}

std::string TempSensor::asString() const {
    std::string line1 = "PreassureSensor";
    std::string line2 = "sensorID: "+sensorID + "\n";
    std::string line3 = "componentID: "+componentID + "\n";
    std::string line4 = "description: "+description + "\n";
    std::string line5 = "lowThreshold: "+std::to_string(lowThreshold) + "\n";
    std::string line6 = "highThreshold: "+std::to_string(highThreshold) + "\n";
    return line1+line2+line3+line4;
}