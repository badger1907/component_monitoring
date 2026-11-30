//
// Created by elean on 29/11/2026.
//

#include "../include/CommandLine.h"
#include "../include/MaintenanceSystem.h"

#include <fstream>
#include <iostream>

void CommandLine::startCommandLine() {
    std::cout<<"Welcome the command line..."<<std::endl;
    std::cout<<"Type help to see the list of commands"<<std::endl;
    bool isRunning = true;
    MaintenanceSystem system = MaintenanceSystem();
    while (isRunning) {
        std::cout << ">>";
        std::string line = getTextInput();
        if (line == "component") {
            std::cout<<"Component type: "<<std::endl;
            std::string type = getCompType();
            std::cout<<"Component name: "<<std::endl;
            std::string name = getTextInput();
            std::cout<<"Component ID : "<<std::endl;
            std::string id = getTextInput();
            system.addComponent(type, name, id);
        }
        else if (line == "sensor") {
            std::cout<<"sensor type: "<<std::endl;
            std::string type = getSensorType();
            std::cout<<"sensor id: "<<std::endl;
            std::string sensorID = getTextInput();
            std::cout<<"component id: "<<std::endl;
            std::string compID = getTextInput();
            Component* comp = system.getComponent(compID);
            if (comp == nullptr) {
                std::cout<<"Component not found"<<std::endl;
                continue;
            }
            std::cout<<"sensor desc: "<<std::endl;
            std::string desc = getTextInput();
            std::cout<<"sensor lower threshold: "<<std::endl;
            double low = getDoubleInput();
            std::cout<<"sensor higher threshold: "<<std::endl;
            double high = getDoubleInput();
            system.addSensor(type, sensorID, compID, desc, low, high);
        }
        else if (line == "work") {
           MaintenanceItem item =  system.performMaintenance();
        }
        else if (line == "start") {
            //std::cout << "Start command received" << std::endl;
            system.startTelemetry();
            //std::cout << "sorted" << std::endl;
        }
        else if (line == "end") {
            system.stopTelemetry();
        }
        else if (line == "report") {
            std::cout<<system.genReport();
        }
        else if (line == "exit") {
            isRunning = false;
            system.stopTelemetry();
        }
        else if (line == "help") {
            std::cout<<"Commands:"<<std::endl;
            std::cout<<"start - starts listening for live telemtry"<<std::endl;
            std::cout<<"end - stops listening for live telemtry"<<std::endl;
            std::cout<<"work - completed work on first item in queue"<<std::endl;
            std::cout<<"component - creates a new component"<<std::endl;
            std::cout<<"sensor - creates a new sensor"<<std::endl;
            std::cout<<"report - generates a report"<<std::endl;
        }
        else {
            std::cout<<"command not recognised - try again"<<std::endl;
        }
    }
}

std::string CommandLine::getTextInput() {
    std::string textInput;
    std::getline(std::cin, textInput);
    while (!validateTextInput(textInput)) {
        std::cout << "\n invalid try again: ";
        std::getline(std::cin, textInput);
    }

    return textInput;
}

double CommandLine::getDoubleInput() {
    std::string textInput;
    std::getline(std::cin, textInput);
    while (!validateDoubleInput(textInput)) {
        std::cout << "\n invalid try again: ";
        std::getline(std::cin, textInput);
    }

    return stod(textInput);
}

double CommandLine::getIntInput() {
    std::string textInput;
    std::getline(std::cin, textInput);
    while (!validateIntInput(textInput)) {
        std::cout << "\n invalid try again: ";
        std::getline(std::cin, textInput);
    }

    return stoi(textInput);
}

std::string CommandLine::getCompType() {
    std::string textInput = getTextInput();
    while (textInput != "engine" &&
           textInput != "computational" &&
           textInput != "landing") {

        std::cout << "Must be engine, computational, or landing. Try again: ";
        textInput = getTextInput();
           }
    return textInput;

}

std::string CommandLine::getSensorType() {
    std::string textInput = getTextInput();
    while (textInput != "temperature" &&
           textInput != "vibration" &&
           textInput != "preassure") {
        std::cout << "must be of type temperature, vibration or preassure" << std::endl;
        textInput = getTextInput();
    }

    return textInput;
}

bool CommandLine::validateTextInput(std::string textInput) {
    if (textInput == "" || textInput.empty()) {
        return false;
    }
    return true;
}

bool CommandLine::validateDoubleInput(std::string textInput) {
    try {
        stod(textInput);
    }
    catch (std::invalid_argument& e) {
        std::cout << "could not convert " << textInput << std::endl;
        return false;
    }
    catch (std::out_of_range& e) {
        std::cout << "could not string to double " << textInput << std::endl;
        return false;

    }
    return true;
}

bool CommandLine::validateIntInput(std::string textInput) {
    try {
        stoi(textInput);
    }
    catch (std::invalid_argument& e) {
        std::cout << "could not convert " << textInput << std::endl;
        return false;
    }
    catch (std::out_of_range& e) {
        std::cout << "could not string to double " << textInput << std::endl;
        return false;

    }
    return true;
}

bool CommandLine::validateIntInput(std::string textInput, int min, int max) {
    try {
        int test = stoi(textInput);
        if (test > max || test < min) {
            return false;
        }
    }
    catch (std::invalid_argument& e) {
        std::cout << "could not convert " << textInput << std::endl;
        return false;
    }
    catch (std::out_of_range& e) {
        std::cout << "could not string to double " << textInput << std::endl;
        return false;
    }
    return true;
}

void CommandLine::writeToFile(std::string text, std::string fileName) {
    std::ofstream outfile(fileName);
    outfile << text;
}


