//
// Created by elean on 29/11/2026.
//

#include "../include/MaintenanceSystem.h"

#include <iostream>
#include <chrono>
#include <thread>
#include <bits/this_thread_sleep.h>

#include "../include/SensorFactory.h"
#include "../include/EngineComponent.h"
#include "../include/LandingComponent.h"
#include "../include/ComputationalComponent.h"
#include "../include/TelemReader.h"

using namespace std::chrono_literals;

MaintenanceSystem::MaintenanceSystem() : telemetryReader("../simulator/data/telem.csv"){

}

MaintenanceSystem::~MaintenanceSystem() {
    stopTelemetry();
}

void MaintenanceSystem::startTelemetry() {
    telemetryThreadRunning = true;
    telemetryThread = std::thread(&MaintenanceSystem::goLiveTelemetry, this);
}

void MaintenanceSystem::stopTelemetry() {
    telemetryThreadRunning = false;

    if (telemetryThread.joinable()) {
        telemetryThread.join();
    }
}

void MaintenanceSystem::goLiveTelemetry() {
    int counter = 0;
    while (telemetryThreadRunning) {
        std::this_thread::sleep_for(100ms);
        std::vector<TelemetryItem> items =  telemetryReader.getTelemetryItems();
        if (items.size() >= counter) {
            for (std::size_t i = counter; i < items.size(); i++) {
                processTelemetry(items[i]);
            }

            counter = items.size();

        }

    }
}

Component* MaintenanceSystem::getComponent(const std::string &componentID) {
    for (const auto& component : components) {
        if (component.get()->getComponentID() == componentID) {
            return component.get();
        }
    }
    return nullptr;
}

void MaintenanceSystem::update(const std::string &sensorID, const std::string &componentID, StateLevel state) {
    //find sensor
    Sensor* sensor =  sensorRegistry[sensorID];
    Component* comp = getComponent(componentID);


    bool isFound = false;
    for (auto item : maintenanceQueue) {
        if (item->getComponentId() == componentID) {
            isFound = true;
        }
    }

    if (!isFound) {
        MaintenanceItem* maintenanceItem = new MaintenanceItem(sensorID, componentID, "");
        maintenanceQueue.push_back(maintenanceItem);
    }

    //dispaly
    std::cout << "Notification received from sensor:\n";
    std::cout << "New state: ";
    switch (state) {
        case StateLevel::NORMAL:
            std::cout << "NORMAL";
            break;

        case StateLevel::WARNING:
            std::cout << "WARNING";
            break;

        case StateLevel::ALERTED:
            std::cout << "ALERTED";
            break;
    }
    std::cout << sensor->asString() << std::endl;
    std::cout << comp->asString() << std::endl;


    std::cout << "\n\n";
}




bool MaintenanceSystem::addSensor(const std::string &type, const std::string &sensorID, const std::string &componentID,
    const std::string &description, double lowThreshold, double highThreshold) {
    auto sensor =  SensorFactory::createSensor(type, sensorID,componentID, description, lowThreshold, highThreshold);

    Component* comp = getComponent(componentID);
    Sensor* sensorPtr = sensor.get();
    sensor->attach(this);
    if (!comp) {return false;}
    try {
        comp->addSensor(std::move(sensor));
    }
    catch (std::exception& e) {
        return false;
    }
    sensorRegistry[sensorID] = sensorPtr;
    return true;

}

bool MaintenanceSystem::addComponent(
    std::string& type,
    std::string& name,
    std::string& componentID) {
    std::unique_ptr<Component> component;
    if (type == "engine") {
        component = std::make_unique< EngineComponent>( componentID, name);
    }
    else if (type == "landing") {
        component = std::make_unique<LandingComponent>(componentID, name);
    }
    else if (type == "computational") {
        component = std::make_unique<ComputationalComponent>(componentID, name);
    }
    else {
        return false;
    }

    components.push_back(std::move(component));
    return true;



    //create comppnent
    //add to list
}

MaintenanceItem MaintenanceSystem::performMaintenance() {
    MaintenanceItem* temp = maintenanceQueue.front();
    maintenanceQueue.erase(maintenanceQueue.begin());
    std::string id = temp->getComponentId();
    Component* component = getComponent(id);
    Sensor* sensor =  sensorRegistry[temp->getRelatedSensor()];
    std::cout << "maintenance completed on: " << component->asString() << std::endl;
    std::cout << "related to a fulat detedted on: " << sensor->asString() << std::endl;
    return *temp;

    //remove from queue
}

void MaintenanceSystem::processTelemetry(TelemetryItem telemetry) {
    std::string sensorID = telemetry.getSensorID();
    Sensor* sensor =  sensorRegistry[sensorID];
    sensor->updateReading(telemetry.getValue());
}

std::string MaintenanceSystem::genReport() const {


    std::string report;
    report.append("maintance queue:\n\n");
    for (auto item : maintenanceQueue) {
        report.append(item->asString()+"\n");
    }
    return report;
}
