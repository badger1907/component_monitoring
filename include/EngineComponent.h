//
// Created by elean on 29/11/2026.
//

#pragma once
#include "Component.h"


class EngineComponent : public Component {
public:
    EngineComponent(
        const std::string& componentID,
        const std::string& name);

    std::string asString() const override;
};
