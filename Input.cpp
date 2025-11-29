#include "Input.h"
#include <iostream>
#include <limits>
#include <string>

bool Input::sanityzeInput(const std::string& input) {
    try {
        int value = std::stoi(input);
        return true;
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Invalid integer input" << std::endl;
        return false;
    }
    catch (const std::out_of_range& e) {
        std::cerr << "Input out of integer range" << std::endl;
        return false;
    }
}

int Input::number(const std::string& message, int min, int max)
{
    while (true)
    {
        std::cout << message << " (" << min << "Е" << max << "):\n> ";

        std::string input;
        std::getline(std::cin, input);

        try {
            int value = std::stoi(input);

            if (value < min) {
                std::cout << "ќшибка: число меньше " << min << ".\n";
                continue;
            }
            if (value > max) {
                std::cout << "ќшибка: число больше " << max << ".\n";
                continue;
            }

            return value;
        }
        catch (...) {
            std::cout << "ќшибка: требуетс€ целое число.\n";
        }
    }
}

bool Input::confirm(const std::string& message) {
    std::cout << message;
    std::string input;
    std::getline(std::cin, input);
    return (input == "Y" || input == "y");
}