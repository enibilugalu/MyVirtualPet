#pragma once
#include <vector>
#include <string>
#include "Pet.h"

class FileHandler
{
private:
    std::string getFilename(const std::string& username) const;

public:
    bool loadPets(std::vector<Pet>& pets, const std::string& username);
    void savePets(const std::vector<Pet>& pets, const std::string& username);
};