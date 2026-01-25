#include "PetPresenter.h"
#include "ConsoleView.h"
#include "PetValidator.h"
#include <iostream>
#include <windows.h>

using namespace std;

const string HEADER =
"++++++++++++++++++++++++++++++++++++++++++++++++++\n"
"+             ВИРТУАЛЬНЫЕ ПИТОМЦЫ         +\n"
"++++++++++++++++++++++++++++++++++++++++++++++++++\n";

const string FOOTER = "\n--------------------------------------------------\n";

void printHeader(const string& title)
{
    cout << HEADER;
    cout << "\n--------------------------------------------------\n";
    cout << "              " << title << "\n";
    cout << "--------------------------------------------------\n";
}

string stringToLower(const string& str)
{
    string result = str;
    for (size_t i = 0; i < result.size(); ++i)
    {
        unsigned char c = result[i];
        if (c >= 'A' && c <= 'Z')
        {
            result[i] = c + ('a' - 'A');
        }
        else if (c >= 192 && c <= 223)
        {
            result[i] = c + 32;
        }
        else if (c == 168)
        {
            result[i] = 184;
        }
    }
    return result;
}

PetPresenter::PetPresenter(AuthManager& a, FileHandler& f)
    : auth(a), fileHandler(f), currentUser(auth.getCurrentUser()) {
}

void PetPresenter::showAuthMenu()
{
    while (true)
    {
        ConsoleView::clearScreen();
        printHeader("АВТОРИЗАЦИЯ");

        string username = ConsoleView::promptString("Имя пользователя: ");
        string password = ConsoleView::promptString("Пароль: ");

        if (auth.authenticate(username, password))
        {
            ConsoleView::showMessage("\n[+] Добро пожаловать, " + username + "!");
            ConsoleView::pause();
            return;
        }
        else
        {
            ConsoleView::showMessage("\n[-] Неверное имя пользователя или пароль!");
            ConsoleView::pause();
        }
    }
}

void PetPresenter::viewUserPets(const string& targetUser)
{
    ConsoleView::clearScreen();
    printHeader("НАБЛЮДЕНИЕ: ПИТОМЦЫ ПОЛЬЗОВАТЕЛЯ " + targetUser);
    cout << "=== [РЕЖИМ НАБЛЮДЕНИЯ] ===\n\n";

    vector<Pet> tmpPets;
    if (fileHandler.loadPets(tmpPets, targetUser))
    {
        if (tmpPets.empty())
        {
            cout << "У пользователя '" << targetUser << "' нет питомцев.\n";
        }
        else
        {
            cout << "Питомцы пользователя '" << targetUser << "':\n\n";
            ConsoleView::showAllPets(tmpPets);
        }
    }
    else
    {
        cout << "Пользователь '" << targetUser << "' не имеет файла с питомцами.\n";
    }
    ConsoleView::pause();
}

void PetPresenter::showAdminMenu()
{
    while (true)
    {
        ConsoleView::clearScreen();
        printHeader("АДМИН-ПАНЕЛЬ");
        ConsoleView::showArt("dog");

        vector<string> users = auth.getAllUsers();
        cout << "Список пользователей:\n";
        for (size_t i = 0; i < users.size(); ++i)
        {
            cout << (i + 1) << ". " << users[i] << (users[i] == "admin" ? " (администратор)" : "") << "\n";
        }

        cout << "\n1. Удалить пользователя\n";
        cout << "2. Наблюдать за питомцами пользователя\n";
        cout << "0. Назад\n";
        cout << FOOTER;

        int choice = ConsoleView::promptInt("Ваш выбор: ", 0, 2);
        if (choice == -1) { ConsoleView::pause(); continue; }

        if (choice == 1)
        {
            string username = ConsoleView::promptString("Введите имя пользователя для удаления: ");
            if (username == "admin")
            {
                ConsoleView::showMessage("\n[-] Нельзя удалить администратора!");
                ConsoleView::pause();
                continue;
            }
            if (auth.deleteUser(username))
            {
                ConsoleView::showMessage("\n[+] Пользователь '" + username + "' удалён.");
                string filename = "pets_" + username + ".txt";
                remove(filename.c_str());
            }
            else
            {
                ConsoleView::showMessage("\n[-] Пользователь не найден.");
            }
            ConsoleView::pause();
        }
        else if (choice == 2)
        {
            string targetUser = ConsoleView::promptString("Введите имя пользователя для наблюдения: ");
            if (targetUser.empty())
            {
                ConsoleView::showMessage("\n[-] Имя не может быть пустым.");
                ConsoleView::pause();
                continue;
            }

            bool exists = false;
            for (const auto& user : auth.getAllUsers())
            {
                if (user == targetUser)
                {
                    exists = true;
                    break;
                }
            }

            if (!exists)
            {
                ConsoleView::showMessage("\n[-] Пользователь '" + targetUser + "' не найден.");
                ConsoleView::pause();
                continue;
            }

            viewUserPets(targetUser);
        }
        else if (choice == 0)
        {
            return;
        }
        else
        {
            ConsoleView::showMessage("\n[-] Неверный выбор.");
            ConsoleView::pause();
        }
    }
}

void PetPresenter::addPet()
{
    string name = ConsoleView::promptString("Имя: ");
    if (!PetValidator::isValidName(name))
    {
        ConsoleView::showMessage("Ошибка: имя не должно быть пустым, содержать пробелы или превышать 30 символов.");
        ConsoleView::pause();
        return;
    }

    string type = ConsoleView::promptString("Тип: ");
    if (!PetValidator::isValidType(type))
    {
        ConsoleView::showMessage("Ошибка: тип не должен быть пустым, содержать пробелы или превышать 20 символов.");
        ConsoleView::pause();
        return;
    }

    int age = ConsoleView::promptInt("Возраст (0-100): ", 0, 100);
    if (age == -1) return;

    int mood = ConsoleView::promptInt("Настроение (0-100): ", 0, 100);
    if (mood == -1) return;

    int hunger = ConsoleView::promptInt("Голод (0-100, 0 — сыт): ", 0, 100);
    if (hunger == -1) return;

    pets.emplace_back(name, type, age, mood, hunger);
    ConsoleView::showMessage("Питомец добавлен!");
    ConsoleView::pause();
}

void PetPresenter::removePet()
{
    if (pets.empty())
    {
        ConsoleView::showMessage("Нет питомцев для удаления.");
        ConsoleView::pause();
        return;
    }
    if (pets.size() == 1)
    {
        ConsoleView::showMessage("Удалён питомец: " + pets[0].getName());
        pets.clear();
        ConsoleView::pause();
        return;
    }
    cout << "\nВыберите питомца для удаления:\n";
    for (size_t i = 0; i < pets.size(); ++i)
    {
        cout << (i + 1) << ". " << pets[i].getName() << "\n";
    }
    int index = ConsoleView::promptInt("Номер: ", 1, static_cast<int>(pets.size()));
    if (index == -1) return;
    string name = pets[index - 1].getName();
    pets.erase(pets.begin() + index - 1);
    ConsoleView::showMessage("Питомец '" + name + "' удалён.");
    ConsoleView::pause();
}

void PetPresenter::feedPet()
{
    int idx = ConsoleView::selectPetIndex(pets);
    if (idx == -1) return;
    int mood = pets[idx].feed();
    ConsoleView::showMessage(
        "Вы покормили " + pets[idx].getName() +
        ". Настроение: " + to_string(mood) +
        ", голод: " + to_string(pets[idx].getHunger())
    );
    ConsoleView::pause();
}

void PetPresenter::playWithPet()
{
    int idx = ConsoleView::selectPetIndex(pets);
    if (idx == -1) return;
    int mood = pets[idx].play();
    ConsoleView::showMessage(
        "Вы поиграли с " + pets[idx].getName() +
        ". Настроение: " + to_string(mood) +
        ", голод: " + to_string(pets[idx].getHunger())
    );
    ConsoleView::pause();
}

void PetPresenter::putPetToSleep()
{
    int idx = ConsoleView::selectPetIndex(pets);
    if (idx == -1) return;
    int mood = pets[idx].sleep();
    ConsoleView::showMessage(
        pets[idx].getName() + " поспал. Настроение: " + to_string(mood) +
        ", голод: " + to_string(pets[idx].getHunger())
    );
    ConsoleView::pause();
}

void PetPresenter::strokePet()
{
    int idx = ConsoleView::selectPetIndex(pets);
    if (idx == -1) return;
    int mood = pets[idx].stroke();
    ConsoleView::showMessage("Вы погладили " + pets[idx].getName() + ". Настроение: " + to_string(mood));
    ConsoleView::pause();
}

void PetPresenter::walkPet()
{
    int idx = ConsoleView::selectPetIndex(pets);
    if (idx == -1)
    {
        ConsoleView::showMessage("Питомец не выбран.");
        ConsoleView::pause();
        return;
    }

    ConsoleView::clearScreen();
    ConsoleView::showSnowArt();
    ConsoleView::showMessage("На улице слишком много снега...");
    ConsoleView::showMessage("Вы не можете выгулять " + pets[idx].getName() + " сегодня.");
    ConsoleView::pause();
}

void PetPresenter::showAllPets()
{
    ConsoleView::showAllPets(pets);
    ConsoleView::pause();
}

void PetPresenter::editPet()
{
    if (pets.empty())
    {
        ConsoleView::showMessage("Нет питомцев для редактирования.");
        ConsoleView::pause();
        return;
    }
    int idx = ConsoleView::selectPetIndex(pets);
    if (idx == -1) return;

    string newName = ConsoleView::promptString("Текущее имя: " + pets[idx].getName() + "\nНовое имя (Enter — оставить): ", true);
    if (newName.empty()) newName = pets[idx].getName();
    if (!PetValidator::isValidName(newName))
    {
        ConsoleView::showMessage("Ошибка: недопустимое имя.");
        ConsoleView::pause();
        return;
    }

    string newType = ConsoleView::promptString("Текущий тип: " + pets[idx].getType() + "\nНовый тип (Enter — оставить): ", true);
    if (newType.empty()) newType = pets[idx].getType();
    if (!PetValidator::isValidType(newType))
    {
        ConsoleView::showMessage("Ошибка: недопустимый тип.");
        ConsoleView::pause();
        return;
    }

    int newAge = ConsoleView::promptInt("Текущий возраст: " + to_string(pets[idx].getAge()) + "\nНовый возраст (0-100): ", 0, 100);
    if (newAge == -1) return;

    int newMood = ConsoleView::promptInt("Текущее настроение: " + to_string(pets[idx].getMood()) + "\nНовое настроение (0-100): ", 0, 100);
    if (newMood == -1) return;

    int newHunger = ConsoleView::promptInt("Текущий голод: " + to_string(pets[idx].getHunger()) + "\nНовый голод (0-100): ", 0, 100);
    if (newHunger == -1) return;

    pets[idx] = Pet(newName, newType, newAge, newMood, newHunger);
    ConsoleView::showMessage("Питомец обновлён!");
    ConsoleView::pause();
}

void PetPresenter::showPetByName()
{
    if (pets.empty())
    {
        ConsoleView::showMessage("Нет питомцев для отображения.");
        ConsoleView::pause();
        return;
    }
    string name = ConsoleView::promptString("Введите имя питомца: ");
    if (name.empty())
    {
        ConsoleView::showMessage("Имя не может быть пустым.");
        ConsoleView::pause();
        return;
    }
    string lowerInput = stringToLower(name);
    bool found = false;
    for (const auto& pet : pets)
    {
        if (stringToLower(pet.getName()) == lowerInput)
        {
            cout << "\nНайден питомец:\n";
            ConsoleView::showSinglePet(pet);
            found = true;
            break;
        }
    }
    if (!found)
    {
        ConsoleView::showMessage("Питомец с именем '" + name + "' не найден.");
    }
    ConsoleView::pause();
}

void PetPresenter::showPetMenu()
{
    if (fileHandler.loadPets(pets, currentUser))
    {
        ConsoleView::showMessage("\n[+] Загружено " + to_string(pets.size()) + " питомцев для пользователя " + currentUser);
    }
    else
    {
        ConsoleView::showMessage("\n[i] Файл с питомцами не найден. Создадим новых!");
    }
    ConsoleView::pause();

    while (true)
    {
        ConsoleView::clearScreen();
        printHeader("МЕНЮ ПИТОМЦЕВ");
        ConsoleView::showArt("cat");

        cout << "Текущий пользователь: " << currentUser << "\n";
        cout << "1. Добавить питомца\n";
        cout << "2. Удалить питомца\n";
        cout << "3. Покормить питомца\n";
        cout << "4. Поиграть с питомцем\n";
        cout << "5. Уложить спать\n";
        cout << "6. Показать всех питомцев\n";
        cout << "7. Погладить питомца\n";
        cout << "8. Редактировать питомца\n";
        cout << "9. Показать одного питомца\n";
        cout << "10. Выгулять питомца\n";
        if (auth.isAdmin())
        {
            cout << "11. Админ-панель\n";
            cout << "12. Сменить пользователя\n";
            cout << "0. Выйти и сохранить\n";
        }
        else
        {
            cout << "11. Сменить пользователя\n";
            cout << "0. Выйти и сохранить\n";
        }
        cout << FOOTER;

        int maxChoice = auth.isAdmin() ? 12 : 11;
        int choice = ConsoleView::promptInt("Ваш выбор: ", 0, maxChoice);
        if (choice == -1) continue;

        switch (choice)
        {
        case 1: addPet(); break;
        case 2: removePet(); break;
        case 3: feedPet(); break;
        case 4: playWithPet(); break;
        case 5: putPetToSleep(); break;
        case 6: showAllPets(); break;
        case 7: strokePet(); break;
        case 8: editPet(); break;
        case 9:
        {
            int idx = ConsoleView::selectPetIndex(pets);
            if (idx != -1)
            {
                ConsoleView::clearScreen();
                printHeader("ПИТОМЕЦ");
                ConsoleView::showSinglePet(pets[idx]);
            }
            else
            {
                ConsoleView::showMessage("\nПитомец не выбран.");
            }
            ConsoleView::pause();
            break;
        }
        case 10: walkPet(); break;
        case 11:
            if (auth.isAdmin())
                showAdminMenu();
            else
            {
                fileHandler.savePets(pets, currentUser);
                return;
            }
            break;
        case 12:
            if (auth.isAdmin())
            {
                fileHandler.savePets(pets, currentUser);
                return;
            }
            break;
        case 0:
            fileHandler.savePets(pets, currentUser);
            ConsoleView::showMessage("\n[+] Данные сохранены. До свидания!");
            exit(0);
        default:
            ConsoleView::showMessage("\n[-] Неверный выбор. Попробуйте снова.");
            ConsoleView::pause();
        }
    }
}

void PetPresenter::start()
{
    if (auth.isUsersFileEmpty())
    {
        ConsoleView::clearScreen();
        printHeader("РЕГИСТРАЦИЯ НОВОГО ПОЛЬЗОВАТЕЛЯ");
        string username = ConsoleView::promptString("Придумайте имя пользователя: ");
        string password = ConsoleView::promptString("Придумайте пароль: ");

        if (auth.registerUser(username, password))
        {
            ConsoleView::showMessage("\n[+] Регистрация успешна! Добро пожаловать, " + username + "!");
            ConsoleView::pause();
        }
        else
        {
            ConsoleView::showMessage("\n[-] Ошибка регистрации. Попробуйте снова.");
            ConsoleView::pause();
            return;
        }
    }
    else
    {
        printHeader("РЕГИСТРАЦИЯ");
        cout << "Вы уже зарегистрированы?\n";
        cout << "1. Да\n";
        cout << "0. Нет\n";
        cout << "Ваш выбор: ";

        int choice = ConsoleView::promptInt("", 0, 1);
        if (choice == -1) choice = 1;

        if (choice == 0)
        {
            printHeader("РЕГИСТРАЦИЯ НОВОГО ПОЛЬЗОВАТЕЛЯ");
            string username = ConsoleView::promptString("Придумайте имя пользователя: ");
            string password = ConsoleView::promptString("Придумайте пароль: ");

            if (auth.registerUser(username, password))
            {
                ConsoleView::showMessage("\n[+] Регистрация успешна! Добро пожаловать, " + username + "!");
                ConsoleView::pause();
            }
            else
            {
                ConsoleView::showMessage("\n[-] Ошибка регистрации. Попробуйте снова.");
                ConsoleView::pause();
                return;
            }
        }
        else
        {
            showAuthMenu();
        }
    }

    showPetMenu();
}

void run()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    system("chcp 1251");
    ConsoleView::clearScreen();

    AuthManager auth;
    FileHandler fileHandler;
    PetPresenter presenter(auth, fileHandler);
    presenter.start();
}