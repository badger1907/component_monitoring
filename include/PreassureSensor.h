//
// Created by elean on 28/11/2026.
//

#pragma once
#include "Sensor.h"


class PreassureSensor : public Sensor {
public:
    PreassureSensor(
        const std::string& sensorID,
        const std::string& componentID,
        const std::string& description,
        double lowThreshold,
        double highThreshold
    );

    PreassureSensor(const std::string &sensorID, const std::string &componentID, const std::string &description);

    StateLevel checkLevel(double value) const override;

    std::string asString() const override;

};
