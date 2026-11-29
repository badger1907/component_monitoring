cmake_minimum_required(VERSION 4.4)
project(ComponentManager)

set(CMAKE_CXX_STANDARD 20)

add_executable(untitled src/main.cpp
        include/stateLevel.h
        include/observer.h
        src/Sensor.cpp
        include/Sensor.h
        src/TempSensor.cpp
        include/TempSensor.h
        include/PreassureSensor.h
        src/PreassureSensor.cpp
        include/VibrationSensor.h
        src/VibrationSensor.cpp
        src/SensorFactory.cpp
        include/SensorFactory.h
        src/Component.cpp
        include/Component.h
        include/EngineComponent.h
        src/EngineComponent.cpp
        include/ComputationalComponent.h
        src/ComputationalComponent.cpp
        include/LandingComponent.h
        src/LandingComponent.cpp
        src/MaintenanceItem.cpp
        include/MaintenanceItem.h
        src/MaintenanceSystem.cpp
        include/MaintenanceSystem.h
        src/TelemetryItem.cpp
        include/TelemetryItem.h
        src/TelemReader.cpp
        include/TelemReader.h
        src/CommandLine.cpp
        include/CommandLine.h)
