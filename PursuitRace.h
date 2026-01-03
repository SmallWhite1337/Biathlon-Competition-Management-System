#ifndef PURSUITRACE_H
#define PURSUITRACE_H

#include "Race.h"
#include "SprintRace.h"
#include <memory>

class PursuitRace : public Race {
private:
    std::shared_ptr<SprintRace> qualifyingRace; // Квалификационный спринт
    std::vector<int> startIntervals; // Стартовые интервалы в секундах

public:
    // Конструкторы
    PursuitRace();
    PursuitRace(const std::string& id, const std::string& name,
        const std::string& date, const std::string& location,
        double distance, std::shared_ptr<SprintRace> qualifier);

    // Геттеры
    std::shared_ptr<SprintRace> getQualifyingRace() const;
    const std::vector<int>& getStartIntervals() const;

    // Сеттеры
    void setQualifyingRace(std::shared_ptr<SprintRace> qualifier);

    // Переопределенные виртуальные методы
    virtual void startRace() override;
    virtual void calculateResults() override;
    virtual void printRaceInfo() const override;
    virtual std::string toString() const override;

    // Специфичные методы
    void calculateStartIntervals();
    void simulatePursuitRace();

    // Статический метод
    static PursuitRace createFromSprint(std::shared_ptr<SprintRace> sprint,
        const std::string& newId = "");
};

#endif // PURSUITRACE_H