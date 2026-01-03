#ifndef SPRINTRACE_H
#define SPRINTRACE_H

#include "Race.h"

class SprintRace : public Race {
private:
    int penaltyLoopSeconds; // Секунд за штрафной круг (обычно 150)
    double pursuitQualifier; // Процент отставания для квалификации в гонку преследования

public:
    // Конструкторы
    SprintRace();
    SprintRace(const std::string& id, const std::string& name,
        const std::string& date, const std::string& location,
        double distance);

    // Геттеры
    int getPenaltyLoopSeconds() const;
    double getPursuitQualifier() const;

    // Сеттеры
    void setPenaltyLoopSeconds(int seconds);
    void setPursuitQualifier(double qualifier);

    // Переопределенные виртуальные методы
    virtual void startRace() override;
    virtual void calculateResults() override;
    virtual void printRaceInfo() const override;
    virtual std::string toString() const override;

    // Специфичные методы
    void simulateSprintRace();
    std::vector<std::shared_ptr<Result>> getPursuitQualifiers() const;

    // Статический метод
    static SprintRace createFromBase(const Race& baseRace, int penaltySeconds = 150);
};

#endif // SPRINTRACE_H