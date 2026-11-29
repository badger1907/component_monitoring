//
// Created by elean on 29/11/2026.
//

#pragma once
#include <string>


class CommandLine {
    public:
    static void startCommandLine();

    static std::string getTextInput();
    static double getDoubleInput();

    double getIntInput();

    static std::string getCompType();

    static std::string getSensorType();

    static bool validateTextInput(std::string textInput);
    static bool validateDoubleInput(std::string textInput);

    static bool validateIntInput(std::string textInput);

    static bool validateIntInput(std::string textInput, int min, int max);

    static void writeToFile(std::string text, std::string fileName);
};



