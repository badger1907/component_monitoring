//
// Created by elean on 29/11/2026.
//

#include "../include/MaintenanceItem.h"

MaintenanceItem::MaintenanceItem(std::string sensorID, std::string componentID, std::string description) :
sensorID(sensorID), componentID(componentID), description(description){
}

std::string MaintenanceItem::asString() const {
    std::string item;
    item.append("compID: " + componentID);
    item.append("sensorID: " + sensorID);
    item.append(" description: " + description);
    return item;
}
