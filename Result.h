#ifndef RESULT_H
#define RESULT_H

#include "Athlete.h"
#include <memory>
#include <vector>
#include <iostream>

class Result {
private:
    std::shared_ptr<Athlete> athlete;   // Спортсмен
    int bibNumber;                      // Стартовый номер
    std::vector<int> shootingResults;   // Результаты стрельбы (0-промах, 1-попадание)
    double totalTime;                   // Общее время в минутах
    int rank;                           // Место в гонке
    int pointsEarned;                   // Заработанные очки
    double skiTime;                     // Время на лыжах
    double shootingTime;                // Время на стрельбе
    int penaltyLoops;                   // Количество штрафных кругов
    bool disqualified;                  // Дисквалифицирован

public:
    // Конструкторы
    Result();
    Result(std::shared_ptr<Athlete> athlete, int bibNumber);

    // Геттеры
    std::shared_ptr<Athlete> getAthlete() const;
    int getBibNumber() const;
    const std::vector<int>& getShootingResults() const;
    double getTotalTime() const;
    int getRank() const;
    int getPointsEarned() const;
    double getSkiTime() const;
    double getShootingTime() const;
    int getPenaltyLoops() const;
    bool isDisqualified() const;

    // Статистика стрельбы
    int getTotalShots() const;
    int getHits() const;
    int getMisses() const;
    double getShootingAccuracy() const;

    // Сеттеры
    void setShootingResults(const std::vector<int>& results);
    void addShootingResult(int result);
    void setTotalTime(double time);
    void setRank(int rank);
    void setPointsEarned(int points);
    void setSkiTime(double time);
    void setShootingTime(double time);
    void setPenaltyLoops(int loops);
    void setDisqualified(bool disq);

    // Методы
    void calculateTotalTime(); // Рассчитать общее время
    void calculatePoints(int maxPoints = 60); // Рассчитать очки

    // Сериализация
    std::string toString() const;

    // Перегрузка операторов сравнения
    bool operator<(const Result& other) const;
    bool operator>(const Result& other) const;
    bool operator==(const Result& other) const;
    bool operator!=(const Result& other) const;

    // Дружественные операторы ввода/вывода
    friend std::ostream& operator<<(std::ostream& os, const Result& result);
    friend std::istream& operator>>(std::istream& is, Result& result);
};

#endif // RESULT_H