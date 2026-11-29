#include <iostream>

// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.

// int main() {
//     // TIP Press <shortcut actionId="RenameElement"/> when your caret is at the <b>lang</b> variable name to see how CLion can help you rename it.
//
//     constexpr auto lang = "C++";
//     std::cout << "Hello and welcome to " << lang << "!\n";
//
//     for (int i = 1; i <= 5; i++) {
//         // TIP Press <shortcut actionId="Debug"/> to start debugging your code. We have set one <icon src="AllIcons.Debugger.Db_set_breakpoint"/> breakpoint for you, but you can always add more by pressing <shortcut actionId="ToggleLineBreakpoint"/>.
//         std::cout << "i = " << i << std::endl;
//     }
//
//     return 0;
//     // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
// }

#include <iostream>

#include "../include/EngineComponent.h"
#include "../include/observer.h"
#include "../include/PreassureSensor.h"
#include "../include/sensor.h"
#include "../include/tempSensor.h"
#include "../include/SensorFactory.h"

class TestObserver : public Observer {
public:
    void update(
        const std::string& sensorID,
        const std::string& componentID,
        StateLevel state
    ) override {
        std::cout << "Notification received from sensor:\n";


        std::cout << "New state: ";

        switch (state) {
            case StateLevel::NORMAL:
                std::cout << "NORMAL";
                break;

            case StateLevel::WARNING:
                std::cout << "WARNING";
                break;

            case StateLevel::ALERTED:
                std::cout << "ALERTED";
                break;
        }

        std::cout << "\n\n";
    }
};

int main()
{
    TestObserver observer;
    auto sensor1 = SensorFactory::createSensor(
        "temperature",
        "TEMP_001",
        "ENGINE_001",
        "ENGINE_001_TEMP",
        10.0,  // lower warning
        90.0// upper warning
    );

    auto sensor2 = SensorFactory::createSensor(
    "preassure",
    "TEMP_001",
    "ENGINE_001",
    "ENGINE_001_TEMP",
    10.0,  // lower warning
    90.0// upper warning
);
    auto sensor3 = SensorFactory::createSensor(
    "vibration",
    "TEMP_001",
    "ENGINE_001",
    "ENGINE_001_TEMP",
    10.0,  // lower warning
    90.0// upper warning
);

std::string var = "test";
EngineComponent eng = EngineComponent(var, var);
eng.addSensor(std::move(sensor1));
    eng.addSensor(std::move(sensor2));
    eng.addSensor(std::move(sensor3));
    std::cout << eng.asString();







    return 0;
}