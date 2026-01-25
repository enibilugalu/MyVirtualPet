#pragma once
#include <string>

class Pet
{
private:
    std::string name;
    std::string type;
    int age;
    int mood;
    int hunger;

public:
    Pet();
    Pet(std::string n, std::string t, int a, int m, int h = 0);

    int feed();
    int play();
    int sleep();
    int stroke();
    void printInfo() const;

    std::string getName() const { return name; }
    std::string getType() const { return type; }
    int getAge() const { return age; }
    int getMood() const { return mood; }
    int getHunger() const { return hunger; }

    void setMood(int m);
    void setHunger(int h);
};