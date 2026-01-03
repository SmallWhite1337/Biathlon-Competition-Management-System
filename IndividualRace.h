#ifndef INDIVIDUALRACE_H
#define INDIVIDUALRACE_H

#include "Race.h"

class IndividualRace : public Race {
private:
    int penaltyPerMiss; // Штраф в секундах за промах (обычно 60 секунд)
    bool hasMassStart;  // Масс-старт или интервальный старт

public:
    // Конструкторы
    IndividualRace();
    IndividualRace(const std::string& id, const std::string& name,
        const std::string& date, const std::string& location,
        double distance, bool massStart = false);

    // Геттеры
    int getPenaltyPerMiss() const;
    bool getHasMassStart() const;

    // Сеттеры
    void setPenaltyPerMiss(int penalty);
    void setHasMassStart(bool massStart);

    // Переопределенные виртуальные методы
    virtual void startRace() override;
    virtual void calculateResults() override;
    virtual void printRaceInfo() const override;
    virtual std::string toString() const override;

    // Специфичные методы
    void simulateIndividualRace();

    // Статический метод
    static IndividualRace createFromBase(const Race& baseRace, int penalty = 60, bool massStart = false);
};

#endif // INDIVIDUALRACE_H