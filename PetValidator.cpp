#include "PetValidator.h"
#include <string>

bool PetValidator::hasSpaces(const std::string& str)
{
    for (size_t i = 0; i < str.length(); ++i)
    {
        if (str[i] == ' ')
            return true;
    }
    return false;
}

bool PetValidator::isValidName(const std::string& name)
{
    return !name.empty() && !hasSpaces(name) && name.length() <= 30;
}

bool PetValidator::isValidType(const std::string& type)
{
    return !type.empty() && !hasSpaces(type) && type.length() <= 20;
}

bool PetValidator::isValidAge(int age)
{
    return age >= 0 && age <= 100;
}

bool PetValidator::isValidMood(int mood)
{
    return mood >= 0 && mood <= 100;
}

bool PetValidator::isValidHunger(int hunger)
{
    return hunger >= 0 && hunger <= 100;
}