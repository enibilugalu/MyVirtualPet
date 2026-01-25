#pragma once
#include <string>

class PetValidator
{
public:
    static bool isValidName(const std::string& name);
    static bool isValidType(const std::string& type);
    static bool isValidAge(int age);
    static bool isValidMood(int mood);
    static bool isValidHunger(int hunger);
    static bool hasSpaces(const std::string& str);
};