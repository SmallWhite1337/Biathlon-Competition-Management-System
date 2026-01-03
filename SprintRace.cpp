#include "SprintRace.h"
#include <algorithm>
#include <random>

// Конструктор по умолчанию
SprintRace::SprintRace()
    : Race(), penaltyLoopSeconds(150), pursuitQualifier(1.2) { // 120% от времени победителя
    discipline = "Sprint";
    shootingStages = 2; // 1 лежа, 1 стоя
    laps = 3;
}

// Основной конструктор
SprintRace::SprintRace(const std::string& id, const std::string& name,
    const std::string& date, const std::string& location,
    double distance)
    : Race(id, name, date, location, distance, 3, 2, "Sprint"),
    penaltyLoopSeconds(150), pursuitQualifier(1.2) {
}

// Геттеры
int SprintRace::getPenaltyLoopSeconds() const { return penaltyLoopSeconds; }
double SprintRace::getPursuitQualifier() const { return pursuitQualifier; }

// Сеттеры
void SprintRace::setPenaltyLoopSeconds(int seconds) {
    if (seconds < 0) throw std::invalid_argument("Penalty seconds cannot be negative");
    penaltyLoopSeconds = seconds;
}

void SprintRace::setPursuitQualifier(double qualifier) {
    if (qualifier < 1.0) throw std::invalid_argument("Qualifier must be >= 1.0");
    pursuitQualifier = qualifier;
}

// Переопределенные виртуальные методы
void SprintRace::startRace() {
    if (isCompleted) {
        throw std::runtime_error("Race has already been completed");
    }

    std::cout << "Starting Sprint Race: " << raceName << std::endl;
    std::cout << "Distance: " << distance << " km" << std::endl;
    std::cout << "Penalty loop: " << penaltyLoopSeconds << " seconds" << std::endl;
    std::cout << "Pursuit qualifier: " << (pursuitQualifier * 100) << "% of winner's time" << std::endl;

    simulateSprintRace();
    calculateResults();
    isCompleted = true;

    std::cout << "Race completed! " << getPursuitQualifiers().size()
        << " athletes qualified for pursuit." << std::endl;
}

void SprintRace::calculateResults() {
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

        // В спринте больше очков за первые места
        results[i]->calculatePoints(60);
    }
}

void SprintRace::printRaceInfo() const {
    Race::printRaceInfo();
    std::cout << "\nSprint Race Specifics:" << std::endl;
    std::cout << "Penalty loop: " << penaltyLoopSeconds << " seconds" << std::endl;
    std::cout << "Pursuit qualifier: " << (pursuitQualifier * 100) << "% of winner's time" << std::endl;
    std::cout << "Shooting order: Prone, Standing" << std::endl;
    std::cout << "Qualified for pursuit: " << getPursuitQualifiers().size() << " athletes" << std::endl;
}

std::string SprintRace::toString() const {
    std::ostringstream oss;
    oss << Race::toString() << ","
        << penaltyLoopSeconds << ","
        << pursuitQualifier << ",Sprint";
    return oss.str();
}

// Специфичные методы
void SprintRace::simulateSprintRace() {
    if (results.empty()) {
        throw std::runtime_error("No participants registered for the race");
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> timeVar(0.95, 1.05);
    std::uniform_real_distribution<> windEffect(0.0, weather.getShootingPenalty());

    for (auto& result : results) {
        if (!result || !result->getAthlete()) continue;

        auto athlete = result->getAthlete();

        // Симуляция времени на лыжах (спринт короче, но интенсивнее)
        double baseTime = athlete->simulateRaceTime(distance) * 0.9; // Быстрее на 10%
        double weatherEffect = 1.0 + (weather.getTemperature() + 10) * 0.005;
        double skiTime = baseTime * timeVar(gen) * weatherEffect;
        result->setSkiTime(skiTime);

        // Симуляция стрельбы (10 выстрелов: 5 лежа, 5 стоя)
        int totalMisses = 0;
        std::vector<int> shootingResults;

        for (int stage = 0; stage < 2; ++stage) {
            bool isProne = (stage == 0);
            double accuracy = isProne ?
                athlete->getProneShootingAccuracy() :
                athlete->getStandingShootingAccuracy();

            accuracy = std::max(0.0, accuracy - windEffect(gen));

            for (int shot = 0; shot < 5; ++shot) {
                std::uniform_real_distribution<> hitDist(0.0, 1.0);
                bool hit = hitDist(gen) <= accuracy;
                shootingResults.push_back(hit ? 1 : 0);
                if (!hit) totalMisses++;
            }
        }

        result->setShootingResults(shootingResults);

        // Время на стрельбу (2 секунды на выстрел в спринте)
        double shootingTime = shootingResults.size() * 2.0;
        result->setShootingTime(shootingTime);

        // Штрафные круги за промахи
        int penaltyLoops = totalMisses;
        result->setPenaltyLoops(penaltyLoops);

        // Время за штрафные круги
        double penaltyTime = penaltyLoops * (penaltyLoopSeconds / 60.0);

        // Общее время
        double totalTime = skiTime + shootingTime + penaltyTime;
        result->setTotalTime(totalTime);
    }
}

std::vector<std::shared_ptr<Result>> SprintRace::getPursuitQualifiers() const {
    if (results.empty() || !isCompleted) return {};

    // Находим время победителя
    auto winner = getResultByRank(1);
    if (!winner) return {};

    double winnerTime = winner->getTotalTime();
    double qualifierTime = winnerTime * pursuitQualifier;

    std::vector<std::shared_ptr<Result>> qualifiers;

    for (const auto& result : results) {
        if (result && !result->isDisqualified() &&
            result->getTotalTime() <= qualifierTime) {
            qualifiers.push_back(result);
        }
    }

    // Сортируем квалифицированных по времени
    std::sort(qualifiers.begin(), qualifiers.end(),
        [](const std::shared_ptr<Result>& a, const std::shared_ptr<Result>& b) {
            return a->getTotalTime() < b->getTotalTime();
        });

    return qualifiers;
}

// Статический метод
SprintRace SprintRace::createFromBase(const Race& baseRace, int penaltySeconds) {
    SprintRace sprint(
        baseRace.getRaceId() + "_SPR",
        baseRace.getRaceName() + " (Sprint)",
        baseRace.getDate(),
        baseRace.getLocation(),
        baseRace.getDistance()
    );
    sprint.setPenaltyLoopSeconds(penaltySeconds);
    sprint.setWeather(baseRace.getWeather());
    return sprint;
}