#include "Pet.h"
#include <iostream>
#include <string>

Pet::Pet()
    : name("Безымянный"), type("Неизвестно"), age(0), mood(50), hunger(20) {
}

Pet::Pet(std::string n, std::string t, int a, int m, int h)
    : name(n), type(t), age(a), mood(m), hunger(h)
{
    if (mood < 0) mood = 0;
    if (mood > 100) mood = 100;
    if (hunger < 0) hunger = 0;
    if (hunger > 100) hunger = 100;
}

int Pet::feed()
{
    hunger -= 30;
    if (hunger < 0) hunger = 0;
    mood += 10;
    if (mood > 100) mood = 100;
    return mood;
}

int Pet::play()
{
    mood += 20;
    if (mood > 100) mood = 100;
    hunger += 5;
    if (hunger > 100) hunger = 100;
    return mood;
}

int Pet::sleep()
{
    mood -= 5;
    if (mood < 0) mood = 0;
    hunger += 10;
    if (hunger > 100) hunger = 100;
    return mood;
}

int Pet::stroke()
{
    mood += 5;
    if (mood > 100) mood = 100;
    return mood;
}

void Pet::printInfo() const
{
    std::string lowerType = type;
    for (size_t i = 0; i < lowerType.size(); ++i)
    {
        unsigned char c = lowerType[i];
        if (c >= 'A' && c <= 'Z')
            lowerType[i] = c + ('a' - 'A');
        else if (c >= 192 && c <= 223)
            lowerType[i] = c + 32;
        else if (c == 168)
            lowerType[i] = 184;
    }

    if (lowerType == "cat" || lowerType == "kot" || lowerType == "кот" || lowerType == "кошка" || lowerType == "koshka")
    {
        std::cout <<
            "  /\\_/\\\n"
            " ( o.o )\n"
            "  > ^ <\n";
    }
    else if (lowerType == "dog" || lowerType == "sobaka" || lowerType == "собака" || lowerType == "пес" || lowerType == "пёс" || lowerType == "pes")
    {
        std::cout <<
            "  / \\__\n"
            " (    @\\___\n"
            " /         O\n"
            "/   (_____/\n"
            "/_____/   \n";
    }
    else if (lowerType == "dinosaur" || lowerType == "dinozavr" || lowerType == "динозавр")
    {
        std::cout <<
            "               __\n"
            "              / _)\n"
            "     _.----._/ /\n"
            "    /         /\n"
            " __/ (  | (  |\n"
            "/__.-'|_|--|_|\n";
    }
    else if (lowerType == "блоха" || lowerType == "bloha" || lowerType == "bloh" || lowerType == "блох")
    {
        std::cout <<
            "^^^^^^^^^^\n"
            "< •    • >\n"
            "<        >\n"
            "**********\n"
            "|        |\n";
    }

    std::cout << "Имя: " << name << "\n"
        << "Тип: " << type << "\n"
        << "Возраст: " << age << "\n"
        << "Настроение: " << mood << "\n"
        << "Голод: " << hunger << "\n";
}

void Pet::setMood(int m)
{
    if (m < 0) mood = 0;
    else if (m > 100) mood = 100;
    else mood = m;
}

void Pet::setHunger(int h)
{
    if (h < 0) hunger = 0;
    else if (h > 100) hunger = 100;
    else hunger = h;
}