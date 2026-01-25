#include "ConsoleView.h"
#include <iostream>
#include <windows.h>
#include <string>

using namespace std;

void ConsoleView::clearScreen()
{
    system("cls");
}

void ConsoleView::pause()
{
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore(10000, '\n');
    cin.get();
}

std::string ConsoleView::promptString(const std::string& prompt, bool allowEmpty)
{
    string input;
    cout << prompt;
    getline(cin, input);
    if (!allowEmpty && input.empty())
    {
        cout << "Ошибка: поле не может быть пустым.\n";
        return "";
    }
    return input;
}

int ConsoleView::promptInt(const std::string& prompt, int min, int max)
{
    int value;
    cout << prompt;
    if (!(cin >> value) || value < min || value > max)
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Ошибка: введите целое число от " << min << " до " << max << ".\n";
        return -1;
    }
    cin.ignore(10000, '\n');
    return value;
}

void ConsoleView::showMessage(const std::string& message)
{
    cout << message << "\n";
}

void ConsoleView::showArt(const std::string& type)
{
    if (type == "cat")
    {
        cout <<
            "  /\\_/\\\n"
            " ( o.o )\n"
            "  > ^ <\n";
    }
    else if (type == "dog")
    {
        cout <<
            "  / \\__\n"
            " (    @\\___\n"
            " /         O\n"
            "/   (_____/\n"
            "/_____/   U\n";
    }
    else if (type == "dinosaur")
    {
        cout <<
            "               __\n"
            "              / _)\n"
            "     _.----._/ /\n"
            "    /         /\n"
            " __/ (  | (  |\n"
            "/__.-'|_|--|_|\n";
    }
}

void ConsoleView::showSnowArt()
{
    cout <<
        "    .-.    \n"
        "   (   ).  \n"
        "  (___(__) \n"
        "   *  *  * \n"
        "  *  *  *  \n"
        " *  *  *   \n"
        "  *  *  *  \n"
        "   *  *  * \n"
        "\n";
}

int ConsoleView::selectPetIndex(const std::vector<Pet>& pets)
{
    if (pets.empty()) return -1;
    if (pets.size() == 1)
    {
        cout << "Выбран питомец: " << pets[0].getName() << "\n";
        return 0;
    }

    cout << "\nВыберите питомца:\n";
    for (size_t i = 0; i < pets.size(); ++i)
    {
        cout << (i + 1) << ". " << pets[i].getName()
            << " (" << pets[i].getType() << ", настроение: "
            << pets[i].getMood() << ", голод: " << pets[i].getHunger() << ")\n";
    }
    cout << "Ваш выбор (1-" << pets.size() << "): ";

    int index;
    cin >> index;
    cin.ignore(10000, '\n');

    if (index < 1 || static_cast<size_t>(index) > pets.size())
        return -1;
    return index - 1;
}

void ConsoleView::showAllPets(const std::vector<Pet>& pets)
{
    if (pets.empty())
    {
        cout << "Список питомцев пуст.\n";
        return;
    }
    for (size_t i = 0; i < pets.size(); ++i)
    {
        cout << "\n[" << (i + 1) << "]\n";
        showSinglePet(pets[i]);
    }
}

void ConsoleView::showSinglePet(const Pet& pet)
{
    pet.printInfo();
}