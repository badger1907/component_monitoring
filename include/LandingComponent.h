//
// Created by elean on 29/11/2026.
//

#pragma once
#include "Component.h"


class LandingComponent : public Component {
public:
    LandingComponent(
        std::string& componentID,
        std::string& name);

    std::string asString() const override;
};
