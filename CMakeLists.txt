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
        src/PreassureSensor.cpp)
