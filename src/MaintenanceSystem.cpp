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
    //std::cout<<"starting thread"<< std::endl;

    if (telemetryThread.joinable()) {
        std::cout << "Telemetry is already running." << std::endl;
        return;
    }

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
    //std::cout<<"starting telem"<< std::endl;
    int counter = 0;
    while (telemetryThreadRunning) {
        std::this_thread::sleep_for(100ms);
        telemetryReader.clearTelemetryItems();
        telemetryReader.processFile();
        std::vector<TelemetryItem> items =  telemetryReader.getTelemetryItems();
        //std::cout<<"checking items"<< std::endl;
        if (items.size() > counter) {
            //std::cout<<"found chnage"<< std::endl;
            for (std::size_t i = counter; i < items.size(); i++) {
                //std::cout<<"process chnage"<<std::endl;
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
    std::string stringState;
    switch (state) {
        case StateLevel::NORMAL:
            stringState = "Normal";
            break;

        case StateLevel::WARNING:
            stringState = "Warning";
            break;

        case StateLevel::ALERTED:
            stringState = "Alerted";
            break;
    }

    bool isFound = false;
    for (auto item : maintenanceQueue) {
        if (item->getComponentId() == componentID) {
            isFound = true;
        }
    }

    if (!isFound) {
        MaintenanceItem* maintenanceItem = new MaintenanceItem(sensorID, componentID, stringState);
        maintenanceQueue.push_back(maintenanceItem);
    }


    //dispaly
    std::cout << "Notification received from sensor:\n";
    std::cout << "New state: "<< std::endl;
    std::cout << stringState<< std::endl;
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
    component->setComponentState(StateLevel::NORMAL);
    Sensor* sensor =  sensorRegistry[temp->getRelatedSensor()];
    std::cout << "maintenance completed on: " << component->asString() << std::endl;
    std::cout << "related to a fault detected on: " << sensor->asString() << std::endl;
    return *temp;

    //remove from queue
}

void MaintenanceSystem::processTelemetry(TelemetryItem telemetry) {
    std::string sensorID = telemetry.getSensorID();

    auto it = sensorRegistry.find(sensorID);
    if (it == sensorRegistry.end() || it->second == nullptr) {
        std::cerr << "Unknown sensor ID: " << sensorID << std::endl;
        return;
    }

    it->second->updateReading(telemetry.getValue());
}

std::string MaintenanceSystem::genReport() const {


    std::string report;
    report.append("maintance queue:\n\n");
    for (auto item : maintenanceQueue) {
        report.append(item->asString()+"\n");
    }
    return report;
}
