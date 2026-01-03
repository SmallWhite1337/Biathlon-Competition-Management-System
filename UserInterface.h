#ifndef USERINTERFACE_H
#define USERINTERFACE_H

#include "Championship.h"
#include "CommandManager.h"
#include "Athlete.h"
#include "Race.h"
#include "IndividualRace.h"
#include "SprintRace.h"
#include "PursuitRace.h"
#include "MassStartRace.h"
#include <memory>
#include <functional>
#include <map>

class UserInterface {
private:
    std::shared_ptr<Championship> championship;
    std::unique_ptr<CommandManager> commandManager;

    // Вспомогательные методы
    void printHeader(const std::string& title) const;
    void printMenu(const std::vector<std::string>& options) const;
    int getMenuChoice(int min, int max) const;

    // Методы управления меню (новые)
    void athleteManagementMenu();
    void raceManagementMenu();
    void championshipStatisticsMenu();
    void fileOperationsMenu();
    void systemOperationsMenu();

    // Методы управления спортсменами
    void addAthlete();
    void editAthlete();
    void deleteAthlete();
    void viewAthletes();
    void searchAthletes();
    void viewAthleteDetails();

    // Методы управления гонками
    void addRace();
    void editRace();
    void deleteRace();
    void viewRaces();
    void conductRace();
    void viewRaceResults();

    // Методы управления чемпионатом
    void viewOverallStandings();
    void viewNationStandings();
    void viewDisciplineStandings();
    void simulateSeason();

    // Файловые операции
    void saveChampionship();
    void loadChampionship();
    void exportResults();

    // Системные операции
    void undo();
    void redo();
    void showCommandHistory();
    void clearData();

    // Вспомогательные методы для ввода данных
    std::string getStringInput(const std::string& prompt) const;
    int getIntInput(const std::string& prompt, int min = INT_MIN, int max = INT_MAX) const;
    double getDoubleInput(const std::string& prompt, double min = -1e9, double max = 1e9) const;
    Gender getGenderInput() const;
    ShootingStats getShootingStatsInput() const;
    WeatherConditions getWeatherInput() const;

    // Команды для Undo/Redo
    void createAddAthleteCommand(std::shared_ptr<Athlete> athlete);
    void createDeleteAthleteCommand(int bibNumber);
    void createAddRaceCommand(std::shared_ptr<Race> race);
    void createDeleteRaceCommand(const std::string& raceId);

public:
    UserInterface();
    ~UserInterface();

    void run();
    void initializeDemoData();
};

#endif // USERINTERFACE_H