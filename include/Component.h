//
// Created by elean on 29/11/2026.
//

#pragma once
#include <memory>
#include <string>

#include "Sensor.h"

class Component {
    protected:
        std::string name;
        std::string componentID;

        StateLevel componentState;

        std::vector<std::unique_ptr<Sensor>> sensors;

    public:
        Component(
            std::string& name,
            std::string& componentID
        );

        Component(const std::string& name, const std::string& string);

        virtual ~Component() = default;

    void addSensor(std::unique_ptr<Sensor> sensor);

    Sensor* getSensor(std::string& sensorID);

    StateLevel getComponentState() const;

    virtual std::string asString() const = 0;

    std::string getName() const;
    std::string getComponentID() const;


};



