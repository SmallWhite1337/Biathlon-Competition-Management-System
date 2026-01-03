#include "IndividualRace.h"
#include <random>
#include <algorithm>

// Конструктор по умолчанию
IndividualRace::IndividualRace()
    : Race(), penaltyPerMiss(60), hasMassStart(false) {
    discipline = "Individual";
    shootingStages = 4; // 2 лежа, 2 стоя
    laps = 5;
}

// Основной конструктор
IndividualRace::IndividualRace(const std::string& id, const std::string& name,
    const std::string& date, const std::string& location,
    double distance, bool massStart)
    : Race(id, name, date, location, distance, 5, 4, "Individual"),
    penaltyPerMiss(60), hasMassStart(massStart) {
}

// Геттеры
int IndividualRace::getPenaltyPerMiss() const { return penaltyPerMiss; }
bool IndividualRace::getHasMassStart() const { return hasMassStart; }

// Сеттеры
void IndividualRace::setPenaltyPerMiss(int penalty) {
    if (penalty < 0) throw std::invalid_argument("Penalty cannot be negative");
    penaltyPerMiss = penalty;
}

void IndividualRace::setHasMassStart(bool massStart) {
    hasMassStart = massStart;
}

// Переопределенные виртуальные методы
void IndividualRace::startRace() {
    if (isCompleted) {
        throw std::runtime_error("Race has already been completed");
    }

    std::cout << "Starting Individual Race: " << raceName << std::endl;
    std::cout << "Distance: " << distance << " km" << std::endl;
    std::cout << "Start type: " << (hasMassStart ? "Mass Start" : "Interval Start") << std::endl;
    std::cout << "Penalty per miss: " << penaltyPerMiss << " seconds" << std::endl;

    simulateIndividualRace();
    calculateResults();
    isCompleted = true;

    std::cout << "Race completed!" << std::endl;
}

void IndividualRace::calculateResults() {
    if (results.empty()) return;

    // Сортируем по времени
    std::sort(results.begin(), results.end(),
        [](const std::shared_ptr<Result>& a, const std::shared_ptr<Result>& b) {
            if (!a || !b) return false;
            return *a < *b;
        });

    // Присваиваем места
    int currentRank = 1;
    for (size_t i = 0; i < results.size(); ++i) {
        if (!results[i]) continue;

        if (results[i]->isDisqualified()) {
            results[i]->setRank(9999);
        }
        else {
            results[i]->setRank(currentRank++);
        }

        // В индивидуальной гонке очки начисляются по стандартной схеме
        results[i]->calculatePoints(60);
    }
}

void IndividualRace::printRaceInfo() const {
    Race::printRaceInfo();
    std::cout << "\nIndividual Race Specifics:" << std::endl;
    std::cout << "Penalty per miss: " << penaltyPerMiss << " seconds" << std::endl;
    std::cout << "Start type: " << (hasMassStart ? "Mass Start" : "Interval Start") << std::endl;
    std::cout << "Shooting order: Prone, Standing, Prone, Standing" << std::endl;
}

std::string IndividualRace::toString() const {
    std::ostringstream oss;
    oss << Race::toString() << ","
        << penaltyPerMiss << ","
        << (hasMassStart ? "1" : "0") << ",Individual";
    return oss.str();
}

// Специфичные методы
void IndividualRace::simulateIndividualRace() {
    if (results.empty()) {
        throw std::runtime_error("No participants registered for the race");
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> timeVar(0.9, 1.1); // Варьирование времени
    std::uniform_real_distribution<> windEffect(0.0, weather.getShootingPenalty());

    for (auto& result : results) {
        if (!result || !result->getAthlete()) continue;

        auto athlete = result->getAthlete();

        // Симуляция времени на лыжах
        double baseTime = athlete->simulateRaceTime(distance);
        double weatherEffect = 1.0 + (weather.getTemperature() + 20) * 0.01; // Холод = медленнее
        double skiTime = baseTime * timeVar(gen) * weatherEffect;
        result->setSkiTime(skiTime);

        // Симуляция стрельбы (20 выстрелов: 5+5+5+5)
        int totalMisses = 0;
        std::vector<int> shootingResults;

        for (int stage = 0; stage < 4; ++stage) {
            bool isProne = (stage == 0 || stage == 2); // 1 и 3 этапы - лежа
            double accuracy = isProne ?
                athlete->getProneShootingAccuracy() :
                athlete->getStandingShootingAccuracy();

            // Корректировка точности из-за погоды
            accuracy = std::max(0.0, accuracy - windEffect(gen));

            for (int shot = 0; shot < 5; ++shot) {
                std::uniform_real_distribution<> hitDist(0.0, 1.0);
                bool hit = hitDist(gen) <= accuracy;
                shootingResults.push_back(hit ? 1 : 0);
                if (!hit) totalMisses++;
            }
        }

        result->setShootingResults(shootingResults);

        // Время на стрельбу (2.5 секунды на выстрел + перезарядка)
        double shootingTime = shootingResults.size() * 2.5;
        result->setShootingTime(shootingTime);

        // Штрафные секунды за промахи
        int penaltySeconds = totalMisses * penaltyPerMiss;
        double penaltyMinutes = penaltySeconds / 60.0;

        // Общее время
        double totalTime = skiTime + shootingTime + penaltyMinutes;
        result->setTotalTime(totalTime);
    }
}

// Статический метод
IndividualRace IndividualRace::createFromBase(const Race& baseRace, int penalty, bool massStart) {
    IndividualRace individual(
        baseRace.getRaceId() + "_IND",
        baseRace.getRaceName() + " (Individual)",
        baseRace.getDate(),
        baseRace.getLocation(),
        baseRace.getDistance(),
        massStart
    );
    individual.setPenaltyPerMiss(penalty);
    individual.setWeather(baseRace.getWeather());
    return individual;
}