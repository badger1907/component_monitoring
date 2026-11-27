//
// Created by elean on 27/11/2026.
//

#pragma once

#include <string>
#include "StateLevel.h"

class Observer {
    public:
    virtual ~Observer() = default;

    virtual void update(
        const std::string& sensorID,
        const std::string& componentID,
        StateLevel state
        ) = 0;
};
