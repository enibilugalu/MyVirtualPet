#pragma once
#include <string>
#include <vector>
#include "Pet.h"

class ConsoleView
{
public:
    static std::string promptString(const std::string& prompt, bool allowEmpty = false);
    static int promptInt(const std::string& prompt, int min = 0, int max = 100);

    static void showMessage(const std::string& message);
    static void showArt(const std::string& type);
    static void showSnowArt();
    static void clearScreen();
    static void pause();

    static int selectPetIndex(const std::vector<Pet>& pets);
    static void showAllPets(const std::vector<Pet>& pets);
    static void showSinglePet(const Pet& pet);
};