//
// Created by elean on 28/11/2026.
//

#include "../include/SensorFactory.h"
#include "../include/VibrationSensor.h"
#include "../include/PreassureSensor.h"
#include "../include/TempSensor.h"

std::unique_ptr<Sensor> SensorFactory::createSensor(
    const std::string &type,
    const std::string &sensorID,
    const std::string &componentID,
    const std::string &description,
    double lowThreshold,
    double highThreshold){
    if (type == "vibration") {
        return std::make_unique<VibrationSensor>(
            sensorID,
            componentID,
            description,
            lowThreshold,
            highThreshold);
    }
    if (type == "temperature") {
        return std::make_unique<TempSensor>(
            sensorID,
            componentID,
            description,
            lowThreshold,
            highThreshold);
    }
    if (type == "preassure") {
        return std::make_unique<PreassureSensor>(
            sensorID,
            componentID,
            description,
            lowThreshold,
            highThreshold);
    }
    throw std::invalid_argument("Unknown sensor type: " + type);
}
