//
// Created by elean on 29/11/2026.
//

#include "../include/EngineComponent.h"

EngineComponent::EngineComponent(
    const std::string& componentID,
    const std::string& name
    )
    :Component(name, componentID)
{}

std::string EngineComponent::asString() const {
    std::string line1 = "Engine component: \n";
    std::string line2 = "Component name: " + name + "\n";
    std::string line3 = "Component ID: " + componentID + "\n";
    return line1 + line2 + line3;
}