//
// Created by elean on 29/11/2026.
//

#include "../include/Component.h"

Component::Component(
    std::string& name,
    std::string& componentID
)
    : name(name),
    componentID(componentID),
    componentState(StateLevel::NORMAL)
{
    if (componentID.empty() || name.empty()) {
        throw std::invalid_argument(
            "Component ID and name cannot be empty."
        );
    }
}

void Component::addSensor(std::unique_ptr<Sensor> sensor) {
    if (!sensor) {
        throw std::invalid_argument("camnnot have null sesnor");
    }

    sensors.push_back(std::move(sensor));
}

Sensor * Component::getSensor(std::string &sensorID) {
    for (const auto& sensor : sensors) {
        if (sensor->getSensorID() == sensorID) {
            return sensor.get();
        }
    }

    return nullptr;
}

StateLevel Component::getComponentState() const {
    return componentState;
}

std::string Component::getName() const {
    return name;
}

std::string Component::getComponentID() const {
    return componentID;
}

void Component::setComponentState(StateLevel level) {
    componentState = level;
}
