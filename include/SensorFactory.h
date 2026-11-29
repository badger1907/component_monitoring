//
// Created by elean on 28/11/2026.
//

#pragma once
#include <memory>

#include "Sensor.h"

class SensorFactory {
    public:

    static std::unique_ptr<Sensor> createSensor(
        const std::string& type,
        const std::string& sensorID,
        const std::string& componentID,
        const std::string& description,
        double lowThreshold,
        double highThreshold);
};



