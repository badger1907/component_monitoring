//
// Created by elean on 28/11/2026.
//

#pragma once
#include "Sensor.h"


class VibrationSensor : public Sensor {
public:
    VibrationSensor(
        const std::string& sensorID,
        const std::string& componentID,
        const std::string& description,
        double lowThreshold,
        double highThreshold
    );

    VibrationSensor(const std::string &sensorID, const std::string &componentID, const std::string &description);

    StateLevel checkLevel(double value) const override;

    std::string asString() const override;

};
