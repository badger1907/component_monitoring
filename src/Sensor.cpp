//
// Created by elean on 27/11/2026.
//

#include "../include/Sensor.h"

#include <algorithm>
#include <cmath>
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
  currentState(StateLevel::NORMAL)
{
    if (sensorID.empty() || componentID.empty() ) {
        throw std::invalid_argument("IDs cannot be empty.");
    }

    if (!std::isfinite(lowThreshold) || !std::isfinite(highThreshold) &&
        !(lowThreshold > highThreshold ||
          highThreshold < lowThreshold )){
            throw std::invalid_argument("Invalid sensor thresholds.");
          }
}

void Sensor::updateReading(const double value) {
    hasReading = true;
    lastReading = value;
    StateLevel newLevel = checkLevel(value);


    if (newLevel != currentState) {
        //if has changed either: normal --> warning (show warn),alerted --> normal (show alerted) alerted --> warning (show warn), warning --> normal ( show alerted)
        if (newLevel == StateLevel::WARNING) {
            currentState = StateLevel::WARNING;
        }
        else {
            currentState = StateLevel::ALERTED;
        }

        notifyObservers();

    }

}

StateLevel Sensor::evaluateReading(double value) const {

    StateLevel newLevel = StateLevel::NORMAL;
    if (hasReading && std::isfinite(value)) {
        if (value < lowThreshold) {
            newLevel = StateLevel::WARNING;
        }
        if (value > highThreshold) {
            newLevel = StateLevel::WARNING;
        }
    }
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

void Sensor::notifyObservers() const {
    for (Observer* observer : observers) {
        observer->update(sensorID,componentID,currentState);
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



