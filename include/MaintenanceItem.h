//
// Created by elean on 29/11/2026.
//
#pragma once
#include "Component.h"
#include "Sensor.h"

class MaintenanceItem {
private:
    std::string sensorID;
    std::string componentID;
    std::string description;

    public:

    MaintenanceItem(std::string sensorID, std::string componentID, std::string description);

    virtual ~MaintenanceItem() = default;

    std::string getRelatedSensor() const {
        return sensorID;
    }

    std::string getComponentId() const {
        return componentID;
    }

    std::string getDescription() const {
        return description;
    }

    std::string asString() const;
};



