//
// Created by elean on 29/11/2026.
//

#pragma once
#include <map>
#include <memory>
#include <queue>
#include <vector>

#include "Component.h"
#include "MaintenanceItem.h"
#include "Observer.h"
#include "TelemetryItem.h"


class MaintenanceSystem : public Observer{
    private:
    std::vector<std::unique_ptr<Component>> components;
    std::map<std::string,Sensor*> sensorRegistry;
    std::queue<MaintenanceItem*> componentQueue;

public:

    MaintenanceSystem() = default;
    virtual ~MaintenanceSystem() = default;

    void update(
        const std::string& sensorID,
        const std::string& componentID,
        StateLevel state
        );

    void addSensor();
    void addComponent();

    void performMaintenance();

    void processTelemetry(TelemetryItem telemetry);

    std::string genReport();


    //update implemented - notify in command line, add to list
    //fix and work though list
    //add new sesnors
    //add new components


};



