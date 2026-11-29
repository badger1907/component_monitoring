#include <iostream>



#include <iostream>

#include "../include/CommandLine.h"
#include "../include/EngineComponent.h"
#include "../include/observer.h"
#include "../include/PreassureSensor.h"
#include "../include/sensor.h"
#include "../include/tempSensor.h"
#include "../include/SensorFactory.h"
#include "../include/MaintenanceSystem.h"



int main()
{


    MaintenanceSystem system = MaintenanceSystem();
    CommandLine CLI = CommandLine();

    system.startTelemetry();
    CLI.start();
    system.startTelemetry();

    // std::string type = "engine";
    // std::string sType = "temperature";
    // std::string name = "eng test";
    // std::string code = "ENG1";
    // std::string description = "test";
    // std::string sID = "TEMP1";
    // system.addComponent(type,name, code);
    // system.addSensor(sType,sID,code,description,0,100);
    //
    // TelemetryItem valid = TelemetryItem(sID,5,50);
    // TelemetryItem invalid = TelemetryItem(sID,10,110);
    //
    // system.processTelemetry(valid);
    // system.processTelemetry(invalid);
    // system.processTelemetry(invalid);
    //
    // std::cout << system.genReport();

    return 0;
}