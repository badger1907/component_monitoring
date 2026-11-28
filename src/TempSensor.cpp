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
