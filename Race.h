#ifndef RACE_H
#define RACE_H

#include "Result.h"
#include "WeatherConditions.h"
#include <vector>
#include <memory>
#include <string>
#include <map>

class Race {
protected:
    std::string raceId;
    std::string raceName;
    std::string date;
    std::string location;
    double distance;           // Дистанция в км
    int laps;                  // Количество кругов
    int shootingStages;        // Количество огневых рубежей
    WeatherConditions weather;
    std::vector<std::shared_ptr<Result>> results;
    bool isCompleted;
    std::string discipline;    // "Sprint", "Individual", etc.

public:
    // Конструкторы
    Race();
    Race(const std::string& id, const std::string& name,
        const std::string& date, const std::string& location,
        double distance, int laps, int shootingStages,
        const std::string& discipline);
    Race(const Race& other);
    virtual ~Race();

    // Геттеры
    std::string getRaceId() const;
    std::string getRaceName() const;
    std::string getDate() const;
    std::string getLocation() const;
    double getDistance() const;
    int getLaps() const;
    int getShootingStages() const;
    WeatherConditions getWeather() const;
    const std::vector<std::shared_ptr<Result>>& getResults() const;
    bool getIsCompleted() const;
    std::string getDiscipline() const;

    // Поиск результатов
    std::shared_ptr<Result> getResultByBibNumber(int bibNumber) const;
    std::shared_ptr<Result> getResultByRank(int rank) const;

    // Сеттеры
    void setRaceId(const std::string& id);
    void setRaceName(const std::string& name);
    void setDate(const std::string& date);
    void setLocation(const std::string& location);
    void setDistance(double dist);
    void setLaps(int laps);
    void setShootingStages(int stages);
    void setWeather(const WeatherConditions& weather);
    void setIsCompleted(bool completed);
    void setDiscipline(const std::string& discipline);

    // Управление результатами
    void addResult(std::shared_ptr<Result> result);
    void removeResult(int bibNumber);
    void clearResults();

    // Виртуальные методы (не абстрактные, с реализацией по умолчанию)
    virtual void startRace(); // Убрали = 0, теперь это обычный виртуальный метод
    virtual void calculateResults();
    virtual void printRaceInfo() const;
    virtual void printResults() const;

    // Статистика гонки
    virtual double getAverageTime() const;
    virtual double getAverageShootingAccuracy() const;
    virtual std::map<std::string, int> getCountryStatistics() const;

    // Сериализация
    virtual std::string toString() const;

    // Перегрузка операторов
    bool operator==(const Race& other) const;
    bool operator!=(const Race& other) const;

    // Дружественные операторы ввода/вывода
    friend std::ostream& operator<<(std::ostream& os, const Race& race);
    friend std::istream& operator>>(std::istream& is, Race& race);
};

#endif // RACE_H