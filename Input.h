#pragma once

#include <string>
class Input {
public:
	static bool sanityzeInput(const std::string& input);
	static int number(const std::string& message, int min, int max);
	static bool confirm(const std::string& message);
};