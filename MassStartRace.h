#ifndef MASSSTARTRACE_H
#define MASSSTARTRACE_H

#include "Race.h"

class MassStartRace : public Race {
private:
    int startLineWidth; // Ширина стартовой линии (метров)
    int qualificationThreshold; // Положение в общем зачете для квалификации

public:
    // Конструкторы
    MassStartRace();
    MassStartRace(const std::string& id, const std::string& name,
        const std::string& date, const std::string& location,
        double distance, int qualificationThreshold = 25);

    // Геттеры
    int getStartLineWidth() const;
    int getQualificationThreshold() const;

    // Сеттеры
    void setStartLineWidth(int width);
    void setQualificationThreshold(int threshold);

    // Переопределенные виртуальные методы
    virtual void startRace() override;
    virtual void calculateResults() override;
    virtual void printRaceInfo() const override;
    virtual std::string toString() const override;

    // Специфичные методы
    void simulateMassStartRace();
    bool isAthleteQualified(std::shared_ptr<Athlete> athlete, int worldCupRank) const;

    // Статический метод
    static MassStartRace createFromBase(const Race& baseRace, int qualification = 25);
};

#endif // MASSSTARTRACE_H