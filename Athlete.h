#ifndef ATHLETE_H
#define ATHLETE_H

#include "Participant.h"
#include <vector>
#include <map>

// Структура для статистики стрельбы
struct ShootingStats {
    int proneHits;      // Попадания лёжа
    int proneAttempts;  // Попытки лёжа
    int standingHits;   // Попадания стоя
    int standingAttempts; // Попытки стоя

    ShootingStats() : proneHits(0), proneAttempts(0),
        standingHits(0), standingAttempts(0) {
    }

    double getProneAccuracy() const;
    double getStandingAccuracy() const;
    double getOverallAccuracy() const;
};

// Класс биатлониста (наследник Participant)
class Athlete : public Participant {
private:
    double skiSpeedRating;      // Рейтинг скорости лыж (0.0-10.0)
    ShootingStats shootingStats; // Статистика стрельбы
    std::string skiBrand;       // Марка лыж
    std::string rifleModel;     // Модель винтовки
    int worldCupRank;           // Место в общем зачёте Кубка мира
    std::map<std::string, int> disciplinePoints; // Очки по дисциплинам

public:
    // Конструкторы
    Athlete();
    Athlete(const std::string& name, const std::string& surname,
        const std::string& country, int birthYear,
        int bibNumber, Gender gender,
        double skiSpeedRating, const ShootingStats& stats,
        const std::string& skiBrand = "", const std::string& rifleModel = "");
    Athlete(const Athlete& other);
    virtual ~Athlete();

    // Геттеры
    double getSkiSpeedRating() const;
    ShootingStats getShootingStats() const;
    std::string getSkiBrand() const;
    std::string getRifleModel() const;
    int getWorldCupRank() const;

    // Методы для работы со статистикой
    double getOverallShootingAccuracy() const;
    double getProneShootingAccuracy() const;
    double getStandingShootingAccuracy() const;
    int getPointsForDiscipline(const std::string& discipline) const;
    const std::map<std::string, int>& getAllDisciplinePoints() const;

    // Сеттеры
    void setSkiSpeedRating(double rating);
    void setShootingStats(const ShootingStats& stats);
    void updateShootingStats(int proneHits, int proneAttempts,
        int standingHits, int standingAttempts);
    void setSkiBrand(const std::string& brand);
    void setRifleModel(const std::string& model);
    void setWorldCupRank(int rank);
    void addDisciplinePoints(const std::string& discipline, int points);

    // Симуляция выступления
    virtual double simulateShooting(int targets, bool isProne) const;
    virtual double simulateRaceTime(double distance) const; // в минутах

    // Переопределённые виртуальные методы
    virtual void printInfo() const override;
    virtual void printShortInfo() const override;
    virtual std::string toString() const override;

    // Перегрузка операторов
    Athlete& operator++(); // Префиксный инкремент (улучшение навыков)
    Athlete operator++(int); // Постфиксный инкремент
    bool operator==(const Athlete& other) const;

    // Дружественные функции
    friend std::ostream& operator<<(std::ostream& os, const Athlete& athlete);
    friend std::istream& operator>>(std::istream& is, Athlete& athlete);

    // Дружественная функция для сравнения по скорости
    friend bool compareBySpeed(const Athlete& a1, const Athlete& a2);

    // Дружественная функция для тренировки
    friend void trainAthlete(Athlete& athlete, double hours);

    // Статические методы
    static Athlete createFromParticipant(const Participant& participant,
        double skiSpeedRating = 5.0);
};

#endif // ATHLETE_H