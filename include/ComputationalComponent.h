//
// Created by elean on 29/11/2026.
//

#pragma once
#include "Component.h"


class ComputationalComponent : public Component {
public:
    ComputationalComponent(
        std::string& componentID,
        std::string& name);

    std::string asString() const override;
};
