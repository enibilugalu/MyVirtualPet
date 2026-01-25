#pragma once
#include <string>
#include <vector>
#include "Pet.h"
#include "AuthManager.h"
#include "FileHandler.h"

void run();

class PetPresenter
{
public:
    AuthManager& auth;
    FileHandler& fileHandler;
    std::vector<Pet> pets;
    std::string currentUser;

    void showAuthMenu();
    void showAdminMenu();
    void showPetMenu();
    void addPet();
    void removePet();
    void feedPet();
    void playWithPet();
    void putPetToSleep();
    void strokePet();
    void editPet();
    void showAllPets();
    void showPetByName();
    void walkPet();
    void viewUserPets(const std::string& targetUser);

public:
    PetPresenter(AuthManager& a, FileHandler& f);
    void start();
};