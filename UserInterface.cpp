#include "UserInterface.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <limits>
#include <fstream>
#include <random>
#include <algorithm>

using namespace std;

// ANSI цветовые коды
namespace Colors {
    const string RESET = "\033[0m";
    const string BLACK = "\033[30m";
    const string RED = "\033[31m";
    const string GREEN = "\033[32m";
    const string YELLOW = "\033[33m";
    const string BLUE = "\033[34m";
    const string MAGENTA = "\033[35m";
    const string CYAN = "\033[36m";
    const string WHITE = "\033[37m";
    const string BRIGHT_RED = "\033[91m";
    const string BRIGHT_GREEN = "\033[92m";
    const string BRIGHT_YELLOW = "\033[93m";
    const string BRIGHT_BLUE = "\033[94m";
    const string BRIGHT_MAGENTA = "\033[95m";
    const string BRIGHT_CYAN = "\033[96m";

    // Стили
    const string BOLD = "\033[1m";
    const string UNDERLINE = "\033[4m";
    const string DIM = "\033[2m";
}

// Конструктор
UserInterface::UserInterface()
    : championship(std::make_shared<Championship>()),
    commandManager(std::make_unique<CommandManager>()) {
}

// Деструктор
UserInterface::~UserInterface() {}

// Запуск интерфейса
void UserInterface::run() {
    bool running = true;

    cout << Colors::BRIGHT_CYAN << "==============================================" << endl;
    cout << "    Biathlon Competition Management System" << endl;
    cout << "    Version 1.0" << endl;
    cout << "==============================================" << Colors::RESET << endl;

    while (running) {
        printHeader("Main Menu");

        vector<string> mainMenu = {
            "Athlete Management",
            "Race Management",
            "Championship Statistics",
            "File Operations",
            "System Operations",
            "Initialize Demo Data",
            "Exit"
        };

        printMenu(mainMenu);
        int choice = getMenuChoice(1, 7);

        try {
            switch (choice) {
            case 1: // Athlete Management
                athleteManagementMenu();
                break;

            case 2: // Race Management
                raceManagementMenu();
                break;

            case 3: // Championship Statistics
                championshipStatisticsMenu();
                break;

            case 4: // File Operations
                fileOperationsMenu();
                break;

            case 5: // System Operations
                systemOperationsMenu();
                break;

            case 6: // Demo Data
                initializeDemoData();
                break;

            case 7: // Exit
                cout << Colors::BRIGHT_GREEN << "\nThank you for using Biathlon Competition Management System!" << endl;
                cout << "Goodbye!" << Colors::RESET << endl;
                running = false;
                break;
            }

        }
        catch (const exception& e) {
            cerr << Colors::BRIGHT_RED << "\nError: " << e.what() << Colors::RESET << endl;
            cout << Colors::DIM << "Press Enter to continue..." << Colors::RESET;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
    }
}

// Меню управления спортсменами
void UserInterface::athleteManagementMenu() {
    bool inMenu = true;

    while (inMenu) {
        system("cls");
        printHeader("Athlete Management");

        vector<string> athleteMenu = {
            "Add New Athlete",
            "Edit Athlete",
            "Delete Athlete",
            "View All Athletes",
            "Search Athletes",
            "View Athlete Details",
            "Back to Main Menu"
        };

        printMenu(athleteMenu);
        int athleteChoice = getMenuChoice(1, 7);

        switch (athleteChoice) {
        case 1:
            system("cls");
            addAthlete();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 2:
            system("cls");
            editAthlete();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 3:
            system("cls");
            deleteAthlete();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 4:
            system("cls");
            viewAthletes();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 5:
            system("cls");
            searchAthletes();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 6:
            system("cls");
            viewAthleteDetails();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 7:
            inMenu = false; // Выход в главное меню
            system("cls");
            break;
        }
    }
}

// Меню управления гонками
void UserInterface::raceManagementMenu() {
    bool inMenu = true;

    while (inMenu) {
        system("cls");
        printHeader("Race Management");

        vector<string> raceMenu = {
            "Add New Race",
            "Edit Race",
            "Delete Race",
            "View All Races",
            "Conduct Race",
            "View Race Results",
            "Back to Main Menu"
        };

        printMenu(raceMenu);
        int raceChoice = getMenuChoice(1, 7);

        switch (raceChoice) {
        case 1:
            system("cls");
            addRace();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 2:
            system("cls");
            editRace();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 3:
            system("cls");
            deleteRace();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 4:
            system("cls");
            viewRaces();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 5:
            system("cls");
            conductRace();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 6:
            system("cls");
            viewRaceResults();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 7:
            inMenu = false; // Выход в главное меню
            system("cls");
            break;
        }
    }
}

// Меню статистики чемпионата
void UserInterface::championshipStatisticsMenu() {
    bool inMenu = true;

    while (inMenu) {
        system("cls");
        printHeader("Championship Statistics");

        vector<string> statsMenu = {
            "Overall Standings",
            "Nation Cup Standings",
            "Discipline Standings",
            "Simulate Season",
            "Back to Main Menu"
        };

        printMenu(statsMenu);
        int statsChoice = getMenuChoice(1, 5);

        switch (statsChoice) {
        case 1:
            system("cls");
            viewOverallStandings();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 2:
            system("cls");
            viewNationStandings();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 3:
            system("cls");
            viewDisciplineStandings();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 4:
            system("cls");
            simulateSeason();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 5:
            inMenu = false; // Выход в главное меню
            system("cls");
            break;
        }
    }
}

// Меню файловых операций
void UserInterface::fileOperationsMenu() {
    bool inMenu = true;

    while (inMenu) {
        system("cls");
        printHeader("File Operations");

        vector<string> fileMenu = {
            "Save Championship",
            "Load Championship",
            "Export Results to CSV",
            "Back to Main Menu"
        };

        printMenu(fileMenu);
        int fileChoice = getMenuChoice(1, 4);

        switch (fileChoice) {
        case 1:
            system("cls");
            saveChampionship();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 2:
            system("cls");
            loadChampionship();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 3:
            system("cls");
            exportResults();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 4:
            inMenu = false; // Выход в главное меню
            system("cls");
            break;
        }
    }
}

// Меню системных операций
void UserInterface::systemOperationsMenu() {
    bool inMenu = true;

    while (inMenu) {
        system("cls");
        printHeader("System Operations");

        vector<string> systemMenu = {
            "Undo Last Action",
            "Redo Last Action",
            "Show Command History",
            "Clear All Data",
            "Back to Main Menu"
        };

        printMenu(systemMenu);
        int systemChoice = getMenuChoice(1, 5);

        switch (systemChoice) {
        case 1:
            system("cls");
            undo();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 2:
            system("cls");
            redo();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 3:
            system("cls");
            showCommandHistory();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 4:
            system("cls");
            clearData();
            cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
            cin.get();
            break;
        case 5:
            inMenu = false; // Выход в главное меню
            system("cls");
            break;
        }
    }
}

// Вспомогательные методы
void UserInterface::printHeader(const string& title) const {
    cout << "\n";
    cout << Colors::BRIGHT_BLUE << "==========================================" << endl;
    cout << "    " << Colors::BOLD << title << Colors::RESET << Colors::BRIGHT_BLUE << endl;
    cout << "==========================================" << Colors::RESET << endl;
}

void UserInterface::printMenu(const vector<string>& options) const {
    for (size_t i = 0; i < options.size(); ++i) {
        if (i == options.size() - 1) {
            // Последний пункт (обычно "Back" или "Exit") выделяем серым
            cout << "  " << Colors::DIM << (i + 1) << ". " << options[i] << Colors::RESET << endl;
        }
        else {
            cout << "  " << Colors::BRIGHT_GREEN << (i + 1) << Colors::RESET << ". " << options[i] << endl;
        }
    }
    cout << Colors::BRIGHT_CYAN << "\nEnter your choice (1-" << options.size() << "): " << Colors::RESET;
}

int UserInterface::getMenuChoice(int min, int max) const {
    int choice;
    while (true) {
        if (cin >> choice) {
            if (choice >= min && choice <= max) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return choice;
            }
        }
        cout << Colors::BRIGHT_RED << "Invalid input. Please enter a number between "
            << min << " and " << max << ": " << Colors::RESET;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string UserInterface::getStringInput(const string& prompt) const {
    string input;
    cout << Colors::BRIGHT_CYAN << prompt << Colors::RESET;
    getline(cin, input);

    // Удаляем лишние пробелы
    size_t start = input.find_first_not_of(" \t");
    size_t end = input.find_last_not_of(" \t");

    if (start == string::npos) {
        return "";
    }

    return input.substr(start, end - start + 1);
}

int UserInterface::getIntInput(const string& prompt, int min, int max) const {
    int value;
    while (true) {
        cout << Colors::BRIGHT_CYAN << prompt << Colors::RESET;
        if (cin >> value) {
            if (value >= min && value <= max) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
        cout << Colors::BRIGHT_RED << "Invalid input. Please enter a number between "
            << min << " and " << max << "." << Colors::RESET << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double UserInterface::getDoubleInput(const string& prompt, double min, double max) const {
    double value;
    while (true) {
        cout << Colors::BRIGHT_CYAN << prompt << Colors::RESET;
        if (cin >> value) {
            if (value >= min && value <= max) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
        cout << Colors::BRIGHT_RED << "Invalid input. Please enter a number between "
            << min << " and " << max << "." << Colors::RESET << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

Gender UserInterface::getGenderInput() const {
    cout << Colors::BRIGHT_YELLOW << "Select gender:" << Colors::RESET << endl;
    cout << "  " << Colors::BRIGHT_GREEN << "1" << Colors::RESET << ". Male" << endl;
    cout << "  " << Colors::BRIGHT_MAGENTA << "2" << Colors::RESET << ". Female" << endl;

    int choice = getMenuChoice(1, 2);
    return (choice == 1) ? Gender::MALE : Gender::FEMALE;
}

ShootingStats UserInterface::getShootingStatsInput() const {
    ShootingStats stats;

    cout << Colors::BRIGHT_YELLOW << "\nEnter shooting statistics:" << Colors::RESET << endl;
    stats.proneAttempts = getIntInput("  Prone attempts: ", 0, 10000);
    stats.proneHits = getIntInput("  Prone hits: ", 0, stats.proneAttempts);
    stats.standingAttempts = getIntInput("  Standing attempts: ", 0, 10000);
    stats.standingHits = getIntInput("  Standing hits: ", 0, stats.standingAttempts);

    return stats;
}

WeatherConditions UserInterface::getWeatherInput() const {
    double temp = getDoubleInput("Temperature (°C): ", -50, 50);
    double wind = getDoubleInput("Wind speed (m/s): ", 0, 50);
    int windDir = getIntInput("Wind direction (degrees): ", 0, 360);
    double visibility = getDoubleInput("Visibility (km): ", 0, 100);

    cout << Colors::BRIGHT_YELLOW << "Weather conditions:" << Colors::RESET << endl;
    cout << "  1. Sunny" << endl;
    cout << "  2. Cloudy" << endl;
    cout << "  3. Snow" << endl;
    cout << "  4. Fog" << endl;
    cout << "  5. Heavy Snow" << endl;

    int condChoice = getMenuChoice(1, 5);
    string conditions;
    switch (condChoice) {
    case 1: conditions = "Sunny"; break;
    case 2: conditions = "Cloudy"; break;
    case 3: conditions = "Snow"; break;
    case 4: conditions = "Fog"; break;
    case 5: conditions = "Heavy Snow"; break;
    }

    int humidity = getIntInput("Humidity (%): ", 0, 100);

    return WeatherConditions(temp, wind, windDir, visibility, conditions, humidity);
}

// Методы управления спортсменами
void UserInterface::addAthlete() {
    printHeader("Add New Athlete");

    string name = getStringInput("First name: ");
    string surname = getStringInput("Last name: ");
    string country = getStringInput("Country: ");
    int birthYear = getIntInput("Birth year: ", 1900, 2024);
    int bibNumber = getIntInput("Bib number: ", 1, 999);

    // Проверяем, нет ли уже спортсмена с таким номером
    if (championship->getAthleteByBibNumber(bibNumber)) {
        cout << Colors::BRIGHT_RED << "Error: Athlete with bib number " << bibNumber << " already exists!" << Colors::RESET << endl;
        return;
    }

    Gender gender = getGenderInput();
    double skiRating = getDoubleInput("Ski speed rating (0.0-10.0): ", 0.0, 10.0);

    ShootingStats stats = getShootingStatsInput();

    string skiBrand = getStringInput("Ski brand: ");
    string rifleModel = getStringInput("Rifle model: ");

    auto athlete = make_shared<Athlete>(
        name, surname, country, birthYear,
        bibNumber, gender, skiRating, stats,
        skiBrand, rifleModel
    );

    // Создаем команду для отмены
    createAddAthleteCommand(athlete);

    cout << Colors::BRIGHT_GREEN << "\nAthlete added successfully!" << Colors::RESET << endl;
    athlete->printShortInfo();
    cout << endl;
}

void UserInterface::editAthlete() {
    printHeader("Edit Athlete");

    int bibNumber = getIntInput("Enter bib number of athlete to edit: ", 1, 999);
    auto athlete = championship->getAthleteByBibNumber(bibNumber);

    if (!athlete) {
        cout << Colors::BRIGHT_RED << "Athlete with bib number " << bibNumber << " not found!" << Colors::RESET << endl;
        return;
    }

    cout << Colors::BRIGHT_YELLOW << "\nCurrent information:" << Colors::RESET << endl;
    athlete->printInfo();

    // Сохраняем ПОЛНУЮ копию старого атлета
    auto oldAthlete = make_shared<Athlete>(*athlete);
    int oldBibNumber = oldAthlete->getBibNumber();

    // Сохраняем текущее состояние чемпионата для отладки
    cout << Colors::DIM << "\nDEBUG: Old bib: " << oldBibNumber << ", Name: " << oldAthlete->getFullName() << Colors::RESET << endl;

    cout << Colors::BRIGHT_YELLOW << "\nEnter new information (press Enter to keep current value):" << Colors::RESET << endl;

    // 1. Редактируем основные поля
    string name = getStringInput("First name [" + athlete->getName() + "]: ");
    if (!name.empty()) {
        try {
            athlete->setName(name);
        }
        catch (const exception& e) {
            cout << Colors::BRIGHT_RED << "Error: " << e.what() << Colors::RESET << endl;
        }
    }

    string surname = getStringInput("Last name [" + athlete->getSurname() + "]: ");
    if (!surname.empty()) {
        try {
            athlete->setSurname(surname);
        }
        catch (const exception& e) {
            cout << Colors::BRIGHT_RED << "Error: " << e.what() << Colors::RESET << endl;
        }
    }

    string country = getStringInput("Country [" + athlete->getCountry() + "]: ");
    if (!country.empty()) {
        try {
            athlete->setCountry(country);
        }
        catch (const exception& e) {
            cout << Colors::BRIGHT_RED << "Error: " << e.what() << Colors::RESET << endl;
        }
    }

    string birthYearStr = getStringInput("Birth year [" + to_string(athlete->getBirthYear()) + "]: ");
    if (!birthYearStr.empty()) {
        try {
            athlete->setBirthYear(stoi(birthYearStr));
        }
        catch (...) {
            cout << Colors::BRIGHT_RED << "Invalid birth year." << Colors::RESET << endl;
        }
    }

    // 2. Редактируем bib number - ОСОБЫЙ СЛУЧАЙ!
    int newBibNumber = athlete->getBibNumber(); // начинаем с текущего
    string newBibStr = getStringInput("Bib number [" + to_string(athlete->getBibNumber()) + "]: ");
    if (!newBibStr.empty()) {
        try {
            newBibNumber = stoi(newBibStr);
            if (newBibNumber != athlete->getBibNumber()) {
                auto existing = championship->getAthleteByBibNumber(newBibNumber);
                if (existing) {
                    cout << Colors::BRIGHT_RED << "Error: Bib number " << newBibNumber << " already exists!" << Colors::RESET << endl;
                    newBibNumber = athlete->getBibNumber(); // откатываем изменение
                }
                else {
                    // Временно сохраняем новый номер
                    athlete->setBibNumber(newBibNumber);
                }
            }
        }
        catch (...) {
            cout << Colors::BRIGHT_RED << "Invalid bib number." << Colors::RESET << endl;
            newBibNumber = athlete->getBibNumber();
        }
    }

    // 3. Редактируем специфичные поля Athlete
    cout << Colors::BRIGHT_YELLOW << "\nEdit biathlon stats:" << Colors::RESET << endl;

    string skiRatingStr = getStringInput("Ski speed rating [" + to_string(athlete->getSkiSpeedRating()) + "]: ");
    if (!skiRatingStr.empty()) {
        try {
            athlete->setSkiSpeedRating(stod(skiRatingStr));
        }
        catch (...) {
            cout << Colors::BRIGHT_RED << "Invalid rating." << Colors::RESET << endl;
        }
    }

    string skiBrand = getStringInput("Ski brand [" + athlete->getSkiBrand() + "]: ");
    if (!skiBrand.empty()) athlete->setSkiBrand(skiBrand);

    string rifleModel = getStringInput("Rifle model [" + athlete->getRifleModel() + "]: ");
    if (!rifleModel.empty()) athlete->setRifleModel(rifleModel);

    // Теперь нужно обновить атлета в championship с новым bib number
    bool bibChanged = (newBibNumber != oldBibNumber);

    if (bibChanged) {
        // Удаляем старую запись
        championship->unregisterAthlete(oldBibNumber);
        // Добавляем с новым номером
        championship->registerAthlete(athlete);
    }

    // СОЗДАЕМ КОМАНДУ ОТМЕНЫ
    auto command = make_unique<GenericCommand<Championship>>(
        championship.get(),
        // executeAction - будет вызвана сразу, но мы ее не используем для редактирования
        [](Championship* champ) {
            // Ничего не делаем при выполнении, так как изменения уже применены
        },
        // undoAction - вызывается при отмене
        [oldAthlete, athlete, oldBibNumber, bibChanged](Championship* champ) {
            cout << Colors::DIM << "DEBUG UNDO: Restoring athlete..." << Colors::RESET << endl;
            cout << Colors::DIM << "DEBUG UNDO: Old bib: " << oldBibNumber
                << ", Current bib: " << athlete->getBibNumber() << Colors::RESET << endl;

            if (bibChanged) {
                // Если bib number менялся, нужно:
                // 1. Удалить текущего атлета (с новым номером)
                champ->unregisterAthlete(athlete->getBibNumber());
                // 2. Восстановить старого атлета (со старым номером)
                champ->registerAthlete(oldAthlete);
            }
            else {
                // Если bib number не менялся, просто восстанавливаем данные
                // Находим атлета по номеру
                auto currentAthlete = champ->getAthleteByBibNumber(oldBibNumber);
                if (currentAthlete) {
                    // Копируем все поля из oldAthlete в currentAthlete
                    *currentAthlete = *oldAthlete;
                }
            }
            cout << Colors::DIM << "DEBUG UNDO: Athlete restored successfully!" << Colors::RESET << endl;
        },
        "Edit athlete: " + athlete->getFullName() + " (bib: " + to_string(oldBibNumber) + ")"
    );

    commandManager->executeCommand(std::move(command));

    cout << Colors::BRIGHT_GREEN << "\nAthlete updated successfully!" << Colors::RESET << endl;
    cout << Colors::BRIGHT_YELLOW << "\nUpdated information:" << Colors::RESET << endl;
    athlete->printInfo();
}

void UserInterface::deleteAthlete() {
    printHeader("Delete Athlete");

    int bibNumber = getIntInput("Enter bib number of athlete to delete: ", 1, 999);
    auto athlete = championship->getAthleteByBibNumber(bibNumber);

    if (!athlete) {
        cout << Colors::BRIGHT_RED << "Athlete with bib number " << bibNumber << " not found!" << Colors::RESET << endl;
        return;
    }

    cout << Colors::BRIGHT_RED << "\nAre you sure you want to delete this athlete?" << Colors::RESET << endl;
    athlete->printShortInfo();
    cout << Colors::BRIGHT_YELLOW << "\nEnter 'YES' to confirm: " << Colors::RESET;

    string confirmation;
    getline(cin, confirmation);

    if (confirmation == "YES") {
        createDeleteAthleteCommand(bibNumber);
        cout << Colors::BRIGHT_GREEN << "Athlete deleted successfully!" << Colors::RESET << endl;
    }
    else {
        cout << Colors::YELLOW << "Deletion cancelled." << Colors::RESET << endl;
    }
}

void UserInterface::viewAthletes() {
    printHeader("All Athletes");

    auto athletes = championship->getAllAthletes();

    if (athletes.empty()) {
        cout << Colors::YELLOW << "No athletes registered." << Colors::RESET << endl;
        return;
    }

    cout << Colors::BRIGHT_BLUE;
    cout << left << setw(8) << "Bib"
        << setw(25) << "Name"
        << setw(15) << "Country"
        << setw(8) << "Age"
        << setw(10) << "Points"
        << setw(10) << "Ski Rating"
        << setw(15) << "Shooting %"
        << endl;
    cout << string(90, '-') << Colors::RESET << endl;

    for (const auto& [bib, athlete] : athletes) {
        if (!athlete) continue;

        // Выделяем первых трех спортсменов по рейтингу
        bool isTop3 = (bib <= 3);

        if (isTop3) {
            cout << Colors::BRIGHT_YELLOW;
        }
        else {
            cout << Colors::RESET;
        }

        cout << left << setw(8) << bib
            << setw(25) << (athlete->getFullName().size() > 24 ?
                athlete->getFullName().substr(0, 24) : athlete->getFullName())
            << setw(15) << (athlete->getCountry().size() > 14 ?
                athlete->getCountry().substr(0, 14) : athlete->getCountry())
            << setw(8) << athlete->getAge()
            << setw(10) << athlete->getTotalPoints()
            << setw(10) << fixed << setprecision(1) << athlete->getSkiSpeedRating()
            << setw(15) << fixed << setprecision(1)
            << (athlete->getOverallShootingAccuracy() * 100) << "%"
            << endl;
    }

    cout << Colors::BRIGHT_CYAN << "\nTotal athletes: " << athletes.size() << Colors::RESET << endl;
}

void UserInterface::searchAthletes() {
    printHeader("Search Athletes");

    string keyword = getStringInput("Enter search keyword (name or country): ");

    if (keyword.empty()) {
        cout << Colors::BRIGHT_RED << "Search keyword cannot be empty!" << Colors::RESET << endl;
        return;
    }

    auto results = championship->searchAthletes(keyword);

    if (results.empty()) {
        cout << Colors::YELLOW << "No athletes found for keyword: " << keyword << Colors::RESET << endl;
        return;
    }

    cout << Colors::BRIGHT_GREEN << "\nFound " << results.size() << " athlete(s):" << Colors::RESET << endl;
    cout << Colors::DIM << string(50, '-') << Colors::RESET << endl;

    for (const auto& athlete : results) {
        if (!athlete) continue;

        cout << Colors::BRIGHT_BLUE << "Bib #" << athlete->getBibNumber() << ": "
            << Colors::RESET << athlete->getFullName() << " ("
            << athlete->getCountry() << ")" << endl;
        cout << Colors::DIM << "  Age: " << Colors::RESET << athlete->getAge()
            << Colors::DIM << ", Points: " << Colors::RESET << athlete->getTotalPoints()
            << Colors::DIM << ", Ski Rating: " << Colors::RESET << fixed << setprecision(1) << athlete->getSkiSpeedRating()
            << Colors::DIM << ", Shooting: " << Colors::RESET << fixed << setprecision(1)
            << (athlete->getOverallShootingAccuracy() * 100) << "%" << endl;
    }
}

void UserInterface::viewAthleteDetails() {
    printHeader("Athlete Details");

    int bibNumber = getIntInput("Enter bib number: ", 1, 999);
    auto athlete = championship->getAthleteByBibNumber(bibNumber);

    if (!athlete) {
        cout << Colors::BRIGHT_RED << "Athlete with bib number " << bibNumber << " not found!" << Colors::RESET << endl;
        return;
    }

    athlete->printInfo();

    // Показать историю участия в гонках
    auto history = athlete->getRaceHistory();
    if (!history.empty()) {
        cout << Colors::BRIGHT_YELLOW << "\n=== Race Participation ===" << Colors::RESET << endl;
        for (const auto& raceId : history) {
            auto race = championship->getRaceById(raceId);
            if (race) {
                auto result = race->getResultByBibNumber(bibNumber);
                if (result) {
                    // Разные цвета в зависимости от места
                    if (result->getRank() == 1) {
                        cout << Colors::BRIGHT_YELLOW;
                    }
                    else if (result->getRank() <= 3) {
                        cout << Colors::BRIGHT_MAGENTA;
                    }
                    else if (result->getRank() <= 10) {
                        cout << Colors::BRIGHT_GREEN;
                    }
                    else {
                        cout << Colors::RESET;
                    }

                    cout << "  " << race->getRaceName()
                        << " - Place: " << result->getRank()
                        << ", Time: " << fixed << setprecision(2) << result->getTotalTime()
                        << ", Points: " << result->getPointsEarned() << Colors::RESET << endl;
                }
            }
        }
    }
}

// Методы управления гонками
void UserInterface::addRace() {
    printHeader("Add New Race");

    cout << Colors::BRIGHT_YELLOW << "Select race type:" << Colors::RESET << endl;
    cout << "  1. Sprint" << endl;
    cout << "  2. Individual" << endl;
    cout << "  3. Pursuit" << endl;
    cout << "  4. Mass Start" << endl;
    cout << "  5. Generic Race" << endl;

    int typeChoice = getMenuChoice(1, 5);

    string id = getStringInput("Race ID: ");
    string name = getStringInput("Race name: ");
    string date = getStringInput("Date (YYYY-MM-DD): ");
    string location = getStringInput("Location: ");
    double distance = getDoubleInput("Distance (km): ", 1, 50);

    shared_ptr<Race> race;

    switch (typeChoice) {
    case 1: // Sprint
    {
        int penaltySeconds = getIntInput("Penalty loop seconds: ", 0, 300);
        auto sprint = make_shared<SprintRace>(id, name, date, location, distance);
        sprint->setPenaltyLoopSeconds(penaltySeconds);
        race = sprint;
    }
    break;

    case 2: // Individual
    {
        int penaltyPerMiss = getIntInput("Penalty per miss (seconds): ", 0, 120);
        bool massStart = getStringInput("Mass start? (yes/no): ") == "yes";
        auto individual = make_shared<IndividualRace>(id, name, date, location, distance, massStart);
        individual->setPenaltyPerMiss(penaltyPerMiss);
        race = individual;
    }
    break;

    case 3: // Pursuit
    {
        cout << Colors::BRIGHT_YELLOW << "Note: Pursuit race requires a completed sprint race for qualification." << Colors::RESET << endl;
        string qualifierId = getStringInput("Qualifying sprint race ID: ");
        auto qualifier = dynamic_pointer_cast<SprintRace>(championship->getRaceById(qualifierId));

        if (!qualifier) {
            cout << Colors::BRIGHT_RED << "Qualifying sprint race not found or not a sprint race!" << Colors::RESET << endl;
            return;
        }

        if (!qualifier->getIsCompleted()) {
            cout << Colors::BRIGHT_RED << "Qualifying sprint race must be completed first!" << Colors::RESET << endl;
            return;
        }

        auto pursuit = make_shared<PursuitRace>(id, name, date, location, distance, qualifier);
        race = pursuit;
    }
    break;

    case 4: // Mass Start
    {
        int qualification = getIntInput("Qualification threshold (World Cup rank): ", 1, 100);
        auto massStart = make_shared<MassStartRace>(id, name, date, location, distance, qualification);
        race = massStart;
    }
    break;

    case 5: // Generic
    {
        int laps = getIntInput("Number of laps: ", 1, 10);
        int stages = getIntInput("Number of shooting stages: ", 1, 5);
        string discipline = getStringInput("Discipline: ");
        race = make_shared<Race>(id, name, date, location, distance, laps, stages, discipline);
    }
    break;
    }

    // Устанавливаем погоду
    cout << Colors::BRIGHT_YELLOW << "\nEnter weather conditions:" << Colors::RESET << endl;
    WeatherConditions weather = getWeatherInput();
    race->setWeather(weather);

    // Создаем команду для отмены
    createAddRaceCommand(race);

    cout << Colors::BRIGHT_GREEN << "\nRace added successfully!" << Colors::RESET << endl;
    race->printRaceInfo();
}

void UserInterface::editRace() {
    printHeader("Edit Race");

    string raceId = getStringInput("Enter race ID to edit: ");
    auto race = championship->getRaceById(raceId);

    if (!race) {
        cout << Colors::BRIGHT_RED << "Race with ID " << raceId << " not found!" << Colors::RESET << endl;
        return;
    }

    cout << Colors::BRIGHT_YELLOW << "\nCurrent information:" << Colors::RESET << endl;
    race->printRaceInfo();

    // Сохраняем старые данные для отмены
    auto oldRace = race;

    cout << Colors::BRIGHT_YELLOW << "\nEnter new information (press Enter to keep current value):" << Colors::RESET << endl;

    string name = getStringInput("Race name [" + race->getRaceName() + "]: ");
    if (!name.empty()) race->setRaceName(name);

    string date = getStringInput("Date [" + race->getDate() + "]: ");
    if (!date.empty()) race->setDate(date);

    string location = getStringInput("Location [" + race->getLocation() + "]: ");
    if (!location.empty()) race->setLocation(location);

    string distanceStr = getStringInput("Distance [" + to_string(race->getDistance()) + "]: ");
    if (!distanceStr.empty()) {
        try {
            race->setDistance(stod(distanceStr));
        }
        catch (...) {
            cout << Colors::BRIGHT_RED << "Invalid distance, keeping current value." << Colors::RESET << endl;
        }
    }

    // Создаем команду для отмены
    auto command = make_unique<GenericCommand<Race>>(
        race.get(),
        [oldRace](Race* current) {
            // При отмене восстанавливаем старые данные
            *current = *oldRace;
        },
        [](Race* current) {
            // При повторе ничего не делаем
        },
        "Edit race: " + raceId
        );

    commandManager->executeCommand(std::move(command));

    cout << Colors::BRIGHT_GREEN << "\nRace updated successfully!" << Colors::RESET << endl;
}

void UserInterface::deleteRace() {
    printHeader("Delete Race");

    string raceId = getStringInput("Enter race ID to delete: ");
    auto race = championship->getRaceById(raceId);

    if (!race) {
        cout << Colors::BRIGHT_RED << "Race with ID " << raceId << " not found!" << Colors::RESET << endl;
        return;
    }

    cout << Colors::BRIGHT_RED << "\nAre you sure you want to delete this race?" << Colors::RESET << endl;
    race->printRaceInfo();
    cout << Colors::BRIGHT_YELLOW << "\nEnter 'YES' to confirm: " << Colors::RESET;

    string confirmation;
    getline(cin, confirmation);

    if (confirmation == "YES") {
        createDeleteRaceCommand(raceId);
        cout << Colors::BRIGHT_GREEN << "Race deleted successfully!" << Colors::RESET << endl;
    }
    else {
        cout << Colors::YELLOW << "Deletion cancelled." << Colors::RESET << endl;
    }
}

void UserInterface::viewRaces() {
    printHeader("All Races");

    auto races = championship->getAllRaces();

    if (races.empty()) {
        cout << Colors::YELLOW << "No races scheduled." << Colors::RESET << endl;
        return;
    }

    cout << Colors::BRIGHT_BLUE;
    cout << left << setw(15) << "Race ID"
        << setw(30) << "Race Name"
        << setw(12) << "Date"
        << setw(20) << "Location"
        << setw(12) << "Distance"
        << setw(15) << "Discipline"
        << setw(12) << "Status"
        << endl;
    cout << string(120, '-') << Colors::RESET << endl;

    for (const auto& race : races) {
        if (!race) continue;

        // Выделяем завершенные гонки зеленым, а запланированные желтым
        if (race->getIsCompleted()) {
            cout << Colors::BRIGHT_GREEN;
        }
        else {
            cout << Colors::BRIGHT_YELLOW;
        }

        cout << left << setw(15) << race->getRaceId()
            << setw(30) << (race->getRaceName().size() > 29 ?
                race->getRaceName().substr(0, 29) : race->getRaceName())
            << setw(12) << race->getDate()
            << setw(20) << (race->getLocation().size() > 19 ?
                race->getLocation().substr(0, 19) : race->getLocation())
            << setw(12) << fixed << setprecision(1) << race->getDistance()
            << setw(15) << race->getDiscipline()
            << setw(12) << (race->getIsCompleted() ? "Completed" : "Scheduled")
            << Colors::RESET << endl;
    }

    cout << Colors::BRIGHT_CYAN << "\nTotal races: " << races.size() << Colors::RESET << endl;
}

void UserInterface::conductRace() {
    printHeader("Conduct Race");

    string raceId = getStringInput("Enter race ID to conduct: ");
    auto race = championship->getRaceById(raceId);

    if (!race) {
        cout << Colors::BRIGHT_RED << "Race with ID " << raceId << " not found!" << Colors::RESET << endl;
        return;
    }

    if (race->getIsCompleted()) {
        cout << Colors::YELLOW << "This race has already been completed!" << Colors::RESET << endl;
        return;
    }

    // Проверяем, есть ли зарегистрированные участники
    if (race->getResults().empty()) {
        cout << Colors::BRIGHT_RED << "No athletes registered for this race!" << Colors::RESET << endl;
        cout << Colors::BRIGHT_YELLOW << "Would you like to register all available athletes? (yes/no): " << Colors::RESET;

        string choice;
        getline(cin, choice);

        if (choice == "yes") {
            auto athletes = championship->getAllAthletes();
            for (const auto& [bib, athlete] : athletes) {
                race->addResult(make_shared<Result>(athlete, bib));
            }
            cout << Colors::BRIGHT_GREEN << "Registered " << athletes.size() << " athletes for the race." << Colors::RESET << endl;
        }
        else {
            return;
        }
    }

    cout << Colors::BRIGHT_YELLOW << "\nConducting race: " << race->getRaceName() << Colors::RESET << endl;
    cout << Colors::DIM << "Participants: " << race->getResults().size() << Colors::RESET << endl;

    try {
        race->startRace();
        race->calculateResults();

        cout << Colors::BRIGHT_GREEN << "\nRace completed successfully!" << Colors::RESET << endl;

        // Обновляем общий зачет
        championship->updateOverallStandings();
        championship->updateNationStandings();
        championship->updateDisciplineStandings();

        // Показать результаты
        race->printResults();

    }
    catch (const exception& e) {
        cerr << Colors::BRIGHT_RED << "Error conducting race: " << e.what() << Colors::RESET << endl;
    }
}

void UserInterface::viewRaceResults() {
    printHeader("Race Results");

    string raceId = getStringInput("Enter race ID: ");
    auto race = championship->getRaceById(raceId);

    if (!race) {
        cout << Colors::BRIGHT_RED << "Race with ID " << raceId << " not found!" << Colors::RESET << endl;
        return;
    }

    if (!race->getIsCompleted()) {
        cout << Colors::YELLOW << "This race has not been conducted yet!" << Colors::RESET << endl;
        return;
    }

    race->printResults();

    // Показать статистику
    cout << Colors::BRIGHT_YELLOW << "\n=== Race Statistics ===" << Colors::RESET << endl;
    cout << Colors::DIM << "Average time: " << Colors::RESET << fixed << setprecision(2) << race->getAverageTime() << " minutes" << endl;
    cout << Colors::DIM << "Average shooting accuracy: " << Colors::RESET << fixed << setprecision(1)
        << (race->getAverageShootingAccuracy() * 100) << "%" << endl;

    auto countryStats = race->getCountryStatistics();
    if (!countryStats.empty()) {
        cout << Colors::BRIGHT_CYAN << "\nParticipants by country:" << Colors::RESET << endl;
        for (const auto& [country, count] : countryStats) {
            cout << "  " << country << ": " << count << endl;
        }
    }
}

// Методы управления чемпионатом
void UserInterface::viewOverallStandings() {
    printHeader("Overall Standings");

    int topN = getIntInput("Show top N athletes (default 20): ", 1, 100);
    championship->printOverallStandings(topN);
}

void UserInterface::viewNationStandings() {
    printHeader("Nation Cup Standings");
    championship->printNationStandings();
}

void UserInterface::viewDisciplineStandings() {
    printHeader("Discipline Standings");

    cout << Colors::BRIGHT_YELLOW << "Select discipline:" << Colors::RESET << endl;
    cout << "  1. Sprint" << endl;
    cout << "  2. Individual" << endl;
    cout << "  3. Pursuit" << endl;
    cout << "  4. Mass Start" << endl;

    int choice = getMenuChoice(1, 4);
    string discipline;

    switch (choice) {
    case 1: discipline = "Sprint"; break;
    case 2: discipline = "Individual"; break;
    case 3: discipline = "Pursuit"; break;
    case 4: discipline = "Mass Start"; break;
    }

    championship->printDisciplineStandings(discipline);
}

void UserInterface::simulateSeason() {
    printHeader("Simulate Season");

    cout << Colors::BRIGHT_YELLOW << "This will conduct all scheduled races that haven't been completed yet." << Colors::RESET << endl;
    cout << Colors::BRIGHT_RED << "Are you sure? (yes/no): " << Colors::RESET;

    string confirmation;
    getline(cin, confirmation);

    if (confirmation != "yes") {
        cout << Colors::YELLOW << "Simulation cancelled." << Colors::RESET << endl;
        return;
    }

    int racesConducted = 0;
    auto races = championship->getAllRaces();

    for (auto& race : races) {
        if (!race || race->getIsCompleted()) continue;

        if (race->getResults().empty()) {
            // Автоматически регистрируем всех спортсменов
            auto athletes = championship->getAllAthletes();
            for (const auto& [bib, athlete] : athletes) {
                race->addResult(make_shared<Result>(athlete, bib));
            }
        }

        try {
            cout << Colors::BRIGHT_YELLOW << "\nConducting: " << race->getRaceName() << Colors::RESET << endl;
            race->startRace();
            race->calculateResults();
            racesConducted++;

        }
        catch (const exception& e) {
            cerr << Colors::BRIGHT_RED << "Error conducting race " << race->getRaceId() << ": " << e.what() << Colors::RESET << endl;
        }
    }

    if (racesConducted > 0) {
        championship->updateOverallStandings();
        championship->updateNationStandings();
        championship->updateDisciplineStandings();

        cout << Colors::BRIGHT_GREEN << "\nSeason simulation completed!" << Colors::RESET << endl;
        cout << Colors::DIM << "Races conducted: " << Colors::RESET << racesConducted << endl;
        cout << Colors::BRIGHT_YELLOW << "\nUpdated standings:" << Colors::RESET << endl;
        championship->printOverallStandings(10);
    }
    else {
        cout << Colors::YELLOW << "No races to conduct." << Colors::RESET << endl;
    }
}

// Файловые операции
void UserInterface::saveChampionship() {
    printHeader("Save Championship");

    string filename = getStringInput("Enter filename to save (default: championship.dat): ");
    if (filename.empty()) {
        filename = "championship.dat";
    }

    try {
        championship->saveToFile(filename);
        cout << Colors::BRIGHT_GREEN << "Championship saved successfully to " << filename << Colors::RESET << endl;
    }
    catch (const exception& e) {
        cerr << Colors::BRIGHT_RED << "Error saving championship: " << e.what() << Colors::RESET << endl;
    }
}

void UserInterface::loadChampionship() {
    printHeader("Load Championship");

    cout << Colors::BRIGHT_RED << "Warning: This will replace all current data!" << Colors::RESET << endl;
    cout << Colors::BRIGHT_YELLOW << "Are you sure? (yes/no): " << Colors::RESET;

    string confirmation;
    getline(cin, confirmation);

    if (confirmation != "yes") {
        cout << Colors::YELLOW << "Load cancelled." << Colors::RESET << endl;
        return;
    }

    string filename = getStringInput("Enter filename to load (default: championship.dat): ");
    if (filename.empty()) {
        filename = "championship.dat";
    }

    try {
        championship->loadFromFile(filename);
        cout << Colors::BRIGHT_GREEN << "Championship loaded successfully from " << filename << Colors::RESET << endl;

        // Очищаем историю команд после загрузки
        commandManager->clearHistory();

    }
    catch (const exception& e) {
        cerr << Colors::BRIGHT_RED << "Error loading championship: " << e.what() << Colors::RESET << endl;
    }
}

void UserInterface::exportResults() {
    printHeader("Export Results");

    string filename = getStringInput("Enter CSV filename (default: results.csv): ");
    if (filename.empty()) {
        filename = "results.csv";
    }

    ofstream file(filename);
    if (!file.is_open()) {
        cerr << Colors::BRIGHT_RED << "Error: Cannot open file " << filename << " for writing." << Colors::RESET << endl;
        return;
    }

    try {
        // Заголовок CSV
        file << "RaceID,RaceName,Date,Location,Discipline,BibNumber,AthleteName,Country,Rank,Time,Points,ShootingAccuracy" << endl;

        auto races = championship->getAllRaces();
        for (const auto& race : races) {
            if (!race || !race->getIsCompleted()) continue;

            string raceId = race->getRaceId();
            string raceName = race->getRaceName();
            string date = race->getDate();
            string location = race->getLocation();
            string discipline = race->getDiscipline();

            // Экранируем кавычки в строках
            auto escape = [](const string& str) -> string {
                if (str.find(',') != string::npos || str.find('"') != string::npos) {
                    return "\"" + str + "\"";
                }
                return str;
                };

            for (const auto& result : race->getResults()) {
                if (!result || !result->getAthlete()) continue;

                auto athlete = result->getAthlete();

                file << escape(raceId) << ","
                    << escape(raceName) << ","
                    << escape(date) << ","
                    << escape(location) << ","
                    << escape(discipline) << ","
                    << result->getBibNumber() << ","
                    << escape(athlete->getFullName()) << ","
                    << escape(athlete->getCountry()) << ","
                    << result->getRank() << ","
                    << fixed << setprecision(2) << result->getTotalTime() << ","
                    << result->getPointsEarned() << ","
                    << fixed << setprecision(1) << (result->getShootingAccuracy() * 100)
                    << endl;
            }
        }

        file.close();
        cout << Colors::BRIGHT_GREEN << "Results exported successfully to " << filename << Colors::RESET << endl;

    }
    catch (const exception& e) {
        cerr << Colors::BRIGHT_RED << "Error exporting results: " << e.what() << Colors::RESET << endl;
        file.close();
    }
}

// Системные операции
void UserInterface::undo() {
    printHeader("Undo Last Action");
    commandManager->undo();
}

void UserInterface::redo() {
    printHeader("Redo Last Action");
    commandManager->redo();
}

void UserInterface::showCommandHistory() {
    printHeader("Command History");
    commandManager->showHistory();
}

void UserInterface::clearData() {
    printHeader("Clear All Data");

    cout << Colors::BRIGHT_RED << "WARNING: This will delete all athletes, races, and command history!" << Colors::RESET << endl;
    cout << Colors::BRIGHT_RED << "This action cannot be undone." << Colors::RESET << endl;
    cout << Colors::BRIGHT_YELLOW << "Enter 'DELETE ALL' to confirm: " << Colors::RESET;

    string confirmation;
    getline(cin, confirmation);

    if (confirmation == "DELETE ALL") {
        // Создаем новый чемпионат
        championship = make_shared<Championship>();
        commandManager->clearHistory();
        cout << Colors::BRIGHT_GREEN << "All data cleared successfully." << Colors::RESET << endl;
    }
    else {
        cout << Colors::YELLOW << "Clear operation cancelled." << Colors::RESET << endl;
    }
}

// Команды для Undo/Redo
void UserInterface::createAddAthleteCommand(shared_ptr<Athlete> athlete) {
    auto command = make_unique<GenericCommand<Championship>>(
        championship.get(),
        [athlete](Championship* champ) {
            // Выполнение: добавить спортсмена
            champ->registerAthlete(athlete);
        },
        [athlete](Championship* champ) {
            // Отмена: удалить спортсмена
            champ->unregisterAthlete(athlete->getBibNumber());
        },
        "Add athlete: " + athlete->getFullName() + " (#" + to_string(athlete->getBibNumber()) + ")"
    );

    commandManager->executeCommand(std::move(command));
}

void UserInterface::createDeleteAthleteCommand(int bibNumber) {
    auto athlete = championship->getAthleteByBibNumber(bibNumber);
    if (!athlete) return;

    // Сохраняем копию спортсмена для отмены
    auto athleteCopy = make_shared<Athlete>(*athlete);

    auto command = make_unique<GenericCommand<Championship>>(
        championship.get(),
        [bibNumber](Championship* champ) {
            // Выполнение: удалить спортсмена
            champ->unregisterAthlete(bibNumber);
        },
        [athleteCopy](Championship* champ) {
            // Отмена: восстановить спортсмена
            champ->registerAthlete(athleteCopy);
        },
        "Delete athlete #" + to_string(bibNumber)
    );

    commandManager->executeCommand(std::move(command));
}

void UserInterface::createAddRaceCommand(shared_ptr<Race> race) {
    auto command = make_unique<GenericCommand<Championship>>(
        championship.get(),
        [race](Championship* champ) {
            // Выполнение: добавить гонку
            champ->addRace(race);
        },
        [race](Championship* champ) {
            // Отмена: удалить гонку
            champ->removeRace(race->getRaceId());
        },
        "Add race: " + race->getRaceName() + " (" + race->getRaceId() + ")"
    );

    commandManager->executeCommand(std::move(command));
}

void UserInterface::createDeleteRaceCommand(const string& raceId) {
    auto race = championship->getRaceById(raceId);
    if (!race) return;

    // Сохраняем копию гонки для отмены
    auto raceCopy = race;

    auto command = make_unique<GenericCommand<Championship>>(
        championship.get(),
        [raceId](Championship* champ) {
            // Выполнение: удалить гонку
            champ->removeRace(raceId);
        },
        [raceCopy](Championship* champ) {
            // Отмена: восстановить гонку
            champ->addRace(raceCopy);
        },
        "Delete race: " + raceId
    );

    commandManager->executeCommand(std::move(command));
}

// Инициализация демо-данных
void UserInterface::initializeDemoData() {
    system("cls");
    printHeader("Initialize Demo Data");

    cout << Colors::BRIGHT_YELLOW << "This will create demo athletes and races." << Colors::RESET << endl;
    cout << Colors::BRIGHT_RED << "Current data will be replaced. Continue? (yes/no): " << Colors::RESET;

    string confirmation;
    getline(cin, confirmation);

    if (confirmation != "yes") {
        cout << Colors::YELLOW << "Operation cancelled." << Colors::RESET << endl;
        return;
    }

    // Очищаем текущие данные
    championship = make_shared<Championship>(
        "Biathlon World Cup 2024/2025",
        "2024/2025",
        "Various Locations",
        "2024-11-24",
        "2025-03-23"
    );
    commandManager->clearHistory();

    // Создаем демо-спортсменов
    vector<shared_ptr<Athlete>> demoAthletes;

    // Норвежские биатлонисты
    ShootingStats stats1;
    stats1.proneAttempts = 500; stats1.proneHits = 480;
    stats1.standingAttempts = 500; stats1.standingHits = 450;

    demoAthletes.push_back(make_shared<Athlete>(
        "Johannes", "Boe", "Norway", 1993, 1, Gender::MALE,
        9.5, stats1, "Fischer", "Anschutz"
    ));

    ShootingStats stats2;
    stats2.proneAttempts = 500; stats2.proneHits = 485;
    stats2.standingAttempts = 500; stats2.standingHits = 440;

    demoAthletes.push_back(make_shared<Athlete>(
        "Sturla", "Laegreid", "Norway", 1997, 2, Gender::MALE,
        8.8, stats2, "Madshus", "Anschutz"
    ));

    // Французские биатлонисты
    ShootingStats stats3;
    stats3.proneAttempts = 500; stats3.proneHits = 475;
    stats3.standingAttempts = 500; stats3.standingHits = 430;

    demoAthletes.push_back(make_shared<Athlete>(
        "Quentin", "Fillon Maillet", "France", 1992, 3, Gender::MALE,
        9.0, stats3, "Rossignol", "Anschutz"
    ));

    // Шведские биатлонисты
    ShootingStats stats4;
    stats4.proneAttempts = 500; stats4.proneHits = 470;
    stats4.standingAttempts = 500; stats4.standingHits = 420;

    demoAthletes.push_back(make_shared<Athlete>(
        "Sebastian", "Samuelsson", "Sweden", 1997, 4, Gender::MALE,
        9.2, stats4, "Atomic", "Anschutz"
    ));

    // Немецкие биатлонисты
    ShootingStats stats5;
    stats5.proneAttempts = 500; stats5.proneHits = 465;
    stats5.standingAttempts = 500; stats5.standingHits = 410;

    demoAthletes.push_back(make_shared<Athlete>(
        "Benedikt", "Doll", "Germany", 1990, 5, Gender::MALE,
        8.5, stats5, "Fischer", "Anschutz"
    ));

    // Регистрируем всех спортсменов
    for (auto& athlete : demoAthletes) {
        championship->registerAthlete(athlete);
    }

    // Создаем демо-гонки
    WeatherConditions weather1(-8.0, 3.0, 180, 15.0, "Sunny", 65);
    WeatherConditions weather2(-5.0, 5.0, 200, 10.0, "Cloudy", 70);
    WeatherConditions weather3(-12.0, 8.0, 220, 5.0, "Snow", 80);

    // Спринт
    auto sprint = make_shared<SprintRace>(
        "WC_SPR_OST_1", "Men's 10km Sprint - Oestersund",
        "2024-11-24", "Oestersund, Sweden", 10.0
    );
    sprint->setWeather(weather1);
    sprint->setPenaltyLoopSeconds(150);

    // Индивидуальная гонка
    auto individual = make_shared<IndividualRace>(
        "WC_IND_OST_1", "Men's 20km Individual - Oestersund",
        "2024-11-26", "Oestersund, Sweden", 20.0, false
    );
    individual->setWeather(weather2);
    individual->setPenaltyPerMiss(60);

    // Масс-старт
    auto massStart = make_shared<MassStartRace>(
        "WC_MASS_OST_1", "Men's 15km Mass Start - Oestersund",
        "2024-11-30", "Oestersund, Sweden", 15.0, 30
    );
    massStart->setWeather(weather3);

    // Регистрируем спортсменов на гонки
    for (auto& athlete : demoAthletes) {
        sprint->addResult(make_shared<Result>(athlete, athlete->getBibNumber()));
        individual->addResult(make_shared<Result>(athlete, athlete->getBibNumber()));
        massStart->addResult(make_shared<Result>(athlete, athlete->getBibNumber()));
    }

    // Добавляем гонки в чемпионат
    championship->addRace(sprint);
    championship->addRace(individual);
    championship->addRace(massStart);

    // Проводим спринт для создания квалификации для преследования
    try {
        sprint->startRace();
        sprint->calculateResults();
    }
    catch (const exception& e) {
        cerr << Colors::BRIGHT_RED << "Error conducting demo sprint: " << e.what() << Colors::RESET << endl;
    }

    // Создаем гонку преследования на основе спринта
    auto pursuit = make_shared<PursuitRace>(
        "WC_PUR_OST_1", "Men's 12.5km Pursuit - Oestersund",
        "2024-11-28", "Oestersund, Sweden", 12.5, sprint
    );
    pursuit->setWeather(weather2);

    // Регистрируем квалифицированных спортсменов на преследование
    auto qualifiers = sprint->getPursuitQualifiers();
    for (auto& qualifier : qualifiers) {
        if (qualifier && qualifier->getAthlete()) {
            pursuit->addResult(make_shared<Result>(qualifier->getAthlete(),
                qualifier->getAthlete()->getBibNumber()));
        }
    }

    championship->addRace(pursuit);

    cout << Colors::BRIGHT_GREEN << "\nDemo data initialized successfully!" << Colors::RESET << endl;
    cout << Colors::BRIGHT_CYAN << "Created " << demoAthletes.size() << " athletes and 4 races." << Colors::RESET << endl;
    cout << Colors::BRIGHT_YELLOW << "\nChampionship information:" << Colors::RESET << endl;
    championship->printChampionshipInfo();

    cout << Colors::DIM << "\nPress Enter to continue..." << Colors::RESET;
    cin.get();
    system("cls");
}