//
// Created by elean on 29/11/2026.
//

#pragma once
#include <string>


class TelemetryItem {
private:
    std::string sensorID;
    double value;
    double timestamp;

public:
    TelemetryItem(std::string& sensorID, double timestamp, double value);
    ~TelemetryItem() = default;

    std::string getSensorID();
    double getValue() const;
    double getTimestamp() const;

};



