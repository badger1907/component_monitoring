#pragma once

#include "Observer.h"

#include <string>
#include <vector>

class Sensor {
    private:


        double lastReading;
        bool hasReading;


        StateLevel notificationState;
        StateLevel currentState;

        std::vector<Observer*> observers;
    protected:

        std::string sensorID;
        std::string componentID;
        std::string description;

        double lowThreshold;
        double highThreshold;
        StateLevel evaluateReading(double value) const;

    public:

        Sensor(
            std::string sensorID,
            std::string componentID,
            std::string description,
            double lowThreshold,
            double highThreshold
        );

    virtual ~Sensor() = default;

    void updateReading(double const value);



    virtual StateLevel checkLevel(double value) const = 0;

    virtual std::string asString() const = 0;

    void attach(Observer* observer);
    void detach(Observer* observer);

    void notifyObservers(StateLevel notificationState) const;

    StateLevel getCurrentState() const;

    double getLastReading() const;

    std::string getComponentID() const;
    std::string getSensorID() const;
};



