#pragma once
#include <string>
#include <vector>

struct User
{
    std::string username;
    std::string password;
};

class AuthManager
{
private:
    std::vector<User> users;
    std::string currentUser;
    const std::string USERS_FILE = "users.dat";

    bool loadUsers();
    bool saveUsers() const;

public:
    AuthManager();
    bool authenticate(const std::string& username, const std::string& password);
    bool registerUser(const std::string& username, const std::string& password);
    std::string getCurrentUser() const;
    bool isUsersFileEmpty() const;
    bool isAdmin() const;
    bool deleteUser(const std::string& username);
    std::vector<std::string> getAllUsers() const;
};