#ifndef PARTICIPANT_H
#define PARTICIPANT_H

#include "Person.h"
#include <vector>
#include <memory>
#include <string>

// Перечисление для пола участника
enum class Gender {
    MALE,
    FEMALE,
    UNKNOWN
};

// Класс участника соревнований (наследник Person)
class Participant : public Person {
protected:
    int bibNumber;              // Стартовый номер
    Gender gender;              // Пол
    int totalPoints;           // Общее количество очков
    int racesParticipated;     // Количество участий в гонках
    std::vector<std::string> raceHistory; // История гонок (ID гонок)

public:
    // Конструкторы
    Participant();
    Participant(const std::string& name, const std::string& surname,
        const std::string& country, int birthYear,
        int bibNumber, Gender gender);
    Participant(const Participant& other);
    virtual ~Participant();

    // Геттеры
    int getBibNumber() const;
    Gender getGender() const;
    int getTotalPoints() const;
    int getRacesParticipated() const;
    const std::vector<std::string>& getRaceHistory() const;
    std::string getGenderString() const;

    // Сеттеры
    void setBibNumber(int number);
    void setGender(Gender gender);
    void setTotalPoints(int points);
    void addPoints(int points); // Добавить очки
    void resetPoints();         // Сбросить очки

    // Методы для управления историей гонок
    void addRaceToHistory(const std::string& raceId);
    bool hasParticipatedInRace(const std::string& raceId) const;
    void clearRaceHistory();

    // Статистика
    double getAveragePoints() const; // Среднее количество очков за гонку

    // Переопределённые виртуальные методы
    virtual void printInfo() const override;
    virtual void printShortInfo() const override;
    virtual std::string toString() const override;

    // Перегрузка операторов
    Participant& operator+=(int points); // Добавление очков
    Participant& operator-=(int points); // Вычитание очков
    bool operator<(const Participant& other) const; // Сравнение по очкам
    bool operator>(const Participant& other) const;
};

// Декларации дружественных операторов
std::ostream& operator<<(std::ostream& os, const Participant& participant);
std::istream& operator>>(std::istream& is, Participant& participant);

#endif // PARTICIPANT_H