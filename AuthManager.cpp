#include "AuthManager.h"
#include <fstream>
#include <iostream>
#include <vector>

AuthManager::AuthManager()
{
    loadUsers();
    bool adminExists = false;
    for (const auto& user : users)
    {
        if (user.username == "admin")
        {
            adminExists = true;
            break;
        }
    }
    if (!adminExists)
    {
        users.push_back({ "admin", "1234" });
        saveUsers();
    }
}

bool AuthManager::loadUsers()
{
    std::ifstream file(USERS_FILE);
    if (!file.is_open())
    {
        return false;
    }

    users.clear();
    std::string line;
    while (std::getline(file, line))
    {
        size_t pos = line.find(' ');
        if (pos != std::string::npos)
        {
            std::string username = line.substr(0, pos);
            std::string password = line.substr(pos + 1);
            users.push_back({ username, password });
        }
    }
    file.close();
    return true;
}

bool AuthManager::saveUsers() const
{
    std::ofstream file(USERS_FILE);
    if (!file.is_open())
    {
        return false;
    }

    for (const auto& user : users)
    {
        file << user.username << " " << user.password << "\n";
    }
    file.close();
    return true;
}

bool AuthManager::authenticate(const std::string& username, const std::string& password)
{
    for (const auto& user : users)
    {
        if (user.username == username && user.password == password)
        {
            currentUser = username;
            return true;
        }
    }
    return false;
}

bool AuthManager::registerUser(const std::string& username, const std::string& password)
{
    for (const auto& user : users)
    {
        if (user.username == username)
        {
            return false;
        }
    }

    users.push_back({ username, password });
    currentUser = username;
    return saveUsers();
}

bool AuthManager::isUsersFileEmpty() const
{
    std::ifstream file(USERS_FILE);
    return !file.is_open() || file.peek() == std::ifstream::traits_type::eof();
}

bool AuthManager::isAdmin() const
{
    return currentUser == "admin";
}

bool AuthManager::deleteUser(const std::string& username)
{
    if (username == "admin")
    {
        return false;
    }

    for (auto it = users.begin(); it != users.end(); ++it)
    {
        if (it->username == username)
        {
            users.erase(it);
            return saveUsers();
        }
    }
    return false;
}

std::vector<std::string> AuthManager::getAllUsers() const
{
    std::vector<std::string> result;
    for (const auto& user : users)
    {
        result.push_back(user.username);
    }
    return result;
}

std::string AuthManager::getCurrentUser() const
{
    return currentUser;
}