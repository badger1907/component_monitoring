//
// Created by elean on 29/11/2026.
//

#pragma once
#include <map>
#include <memory>
#include <thread>
#include <vector>

#include "Component.h"
#include "MaintenanceItem.h"
#include "Observer.h"
#include "TelemetryItem.h"
#include "TelemReader.h"


class MaintenanceSystem : public Observer{
    private:
    std::vector<std::unique_ptr<Component>> components;
    std::map<std::string,Sensor*> sensorRegistry;
    std::vector<MaintenanceItem*> maintenanceQueue;
    TelemReader telemetryReader;
    std::thread telemetryThread;
    std::atomic<bool> telemetryThreadRunning{false};

public:

    MaintenanceSystem();
    virtual ~MaintenanceSystem();

    void goLiveTelemetry();
    void startTelemetry();
    void stopTelemetry();
    void update(
        const std::string& sensorID,
        const std::string& componentID,
        StateLevel state
        );

    bool addSensor(
        const std::string &type,
        const std::string &sensorID,
        const std::string &componentID,
        const std::string &description,
        double lowThreshold,
        double highThreshold);

    bool addComponent(
        std::string& type,
        std::string& name,
        std::string& componentID
        );

    MaintenanceItem performMaintenance();

    void processTelemetry(TelemetryItem telemetry);

    std::string genReport() const;

    Component* getComponent(const std::string& componentID);


    //update implemented - notify in command line, add to list
    //fix and work though list
    //add new sesnors
    //add new components


};



