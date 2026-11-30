//
// Created by elean on 29/11/2026.
//
#include "../include/ComputationalComponent.h"
#include "../include/Sensor.h"

ComputationalComponent::ComputationalComponent(
    std::string& componentID,
    std::string& name
    )
    :Component(name,componentID)
{}

std::string ComputationalComponent::asString() const {
    std::string line1 = "Computational component: \n";
    std::string line2 = "Component name: " + name + "\n";
    std::string line3 = "Component ID: " + componentID + "\n";
    std::string line4 = "Attached sensors:\n";
    std::string sensorsString = "";
    for (const auto& sensor : sensors) {
        std::string line = sensor.get()->asString();
        sensorsString.append(line);
        sensorsString += "\n";
    }
    return line1 + line2 + line3 + line4 + sensorsString;
}