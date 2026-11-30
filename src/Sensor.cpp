//
// Created by elean on 27/11/2026.
//

#include "../include/Sensor.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>

Sensor::Sensor(
    std::string sensorID,
    std::string componentID,
    std::string description,
    double lowThreshold,
    double highThreshold
    )
: sensorID(sensorID),
  componentID(componentID),
  description(description),
  lowThreshold(lowThreshold),
  highThreshold(highThreshold),
  hasReading(false),
  lastReading(0),
  currentState(StateLevel::NORMAL),
 notificationState(StateLevel::NORMAL)
{
    if (sensorID.empty() || componentID.empty() ) {
        throw std::invalid_argument("IDs cannot be empty.");
    }

    if (!std::isfinite(lowThreshold) ||
        !std::isfinite(highThreshold) ||
        lowThreshold >= highThreshold)
        {
            throw std::invalid_argument("Invalid sensor thresholds.");
          }
}

void Sensor::updateReading(const double value) {
    lastReading = value;
    hasReading = true;
    StateLevel newLevel = checkLevel(value);
    std::cout << "Reading: " << value << '\n';
    std::cout << "Current state: " << static_cast<int>(currentState) << '\n';
    std::cout << "New state: " << static_cast<int>(newLevel) << '\n';


    if (newLevel != currentState) {
        std::cout<<"change"<<std::endl;


        if (newLevel == StateLevel::WARNING) {
            notificationState = StateLevel::WARNING;
            std::cout<<"warning"<<std::endl;

        }
        else {
            notificationState = StateLevel::ALERTED;
            std::cout<<"alerted"<<std::endl;
        }

        currentState = newLevel;
        notifyObservers(notificationState);



    }

}

StateLevel Sensor::evaluateReading(double value) const {

    StateLevel newLevel = StateLevel::NORMAL;
    if (hasReading && std::isfinite(value)) {
        if (value < lowThreshold) {
            newLevel = StateLevel::WARNING;
            std::cout<<"warning";
        }
        if (value > highThreshold) {
            newLevel = StateLevel::WARNING;
            std::cout<<"warning";
        }
    }
    std::cout<<"new level: "<<std::endl;
    return newLevel;
}

void Sensor::attach(Observer *observer) {

    if (observer == nullptr) {
        return;
    }

    if (std::find(observers.begin(), observers.end(), observer)
        == observers.end()) {
        observers.push_back(observer);
        }
}

void Sensor::detach(Observer *observer) {
    observers.erase(
        std::remove(observers.begin(), observers.end(), observer),
        observers.end()
    );
}

void Sensor::notifyObservers(StateLevel notificationState) const {
    for (Observer* observer : observers) {
        observer-> update(sensorID,componentID,notificationState);
    }
}

StateLevel Sensor::getCurrentState() const {
    return currentState;
}

double Sensor::getLastReading() const {
    return lastReading;
}

std::string Sensor::getComponentID() const {
    return componentID;
}

std::string Sensor::getSensorID() const {
    return sensorID;
}



