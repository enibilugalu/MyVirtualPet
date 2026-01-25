#include "FileHandler.h"
#include <fstream>
#include <iostream>

std::string FileHandler::getFilename(const std::string& username) const
{
    return "pets_" + username + ".txt";
}

bool FileHandler::loadPets(std::vector<Pet>& pets, const std::string& username)
{
    pets.clear();
    std::ifstream file(getFilename(username));
    if (!file.is_open())
    {
        return false;
    }

    std::string name, type;
    int age, mood, hunger;

    while (file >> name >> type >> age >> mood >> hunger)
    {
        pets.emplace_back(name, type, age, mood, hunger);
    }

    file.close();
    return true;
}

void FileHandler::savePets(const std::vector<Pet>& pets, const std::string& username)
{
    std::ofstream file(getFilename(username));
    if (!file.is_open())
    {
        return;
    }

    for (const auto& pet : pets)
    {
        file << pet.getName() << " "
            << pet.getType() << " "
            << pet.getAge() << " "
            << pet.getMood() << " "
            << pet.getHunger() << "\n";
    }

    file.close();
}