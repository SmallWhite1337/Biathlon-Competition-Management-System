#include "PursuitRace.h"
#include <algorithm>
#include <random>

// Конструктор по умолчанию
PursuitRace::PursuitRace()
    : Race(), qualifyingRace(nullptr) {
    discipline = "Pursuit";
    shootingStages = 4; // 2 лежа, 2 стоя
    laps = 5;
}

// Основной конструктор
PursuitRace::PursuitRace(const std::string& id, const std::string& name,
    const std::string& date, const std::string& location,
    double distance, std::shared_ptr<SprintRace> qualifier)
    : Race(id, name, date, location, distance, 5, 4, "Pursuit"),
    qualifyingRace(qualifier) {

    if (!qualifier) {
        throw std::invalid_argument("Qualifying race cannot be null");
    }
    if (!qualifier->getIsCompleted()) {
        throw std::invalid_argument("Qualifying race must be completed");
    }
}

// Геттеры
std::shared_ptr<SprintRace> PursuitRace::getQualifyingRace() const {
    return qualifyingRace;
}

const std::vector<int>& PursuitRace::getStartIntervals() const {
    return startIntervals;
}

// Сеттеры
void PursuitRace::setQualifyingRace(std::shared_ptr<SprintRace> qualifier) {
    if (!qualifier) {
        throw std::invalid_argument("Qualifying race cannot be null");
    }
    if (!qualifier->getIsCompleted()) {
        throw std::runtime_error("Qualifying race must be completed first");
    }
    qualifyingRace = qualifier;
}

// Переопределенные виртуальные методы
void PursuitRace::startRace() {
    if (isCompleted) {
        throw std::runtime_error("Race has already been completed");
    }

    if (!qualifyingRace || !qualifyingRace->getIsCompleted()) {
        throw std::runtime_error("Qualifying race is not completed");
    }

    std::cout << "Starting Pursuit Race: " << raceName << std::endl;
    std::cout << "Distance: " << distance << " km" << std::endl;
    std::cout << "Based on qualifying sprint: " << qualifyingRace->getRaceName() << std::endl;

    calculateStartIntervals();
    simulatePursuitRace();
    calculateResults();
    isCompleted = true;

    std::cout << "Pursuit race completed!" << std::endl;
}

void PursuitRace::calculateResults() {
    if (results.empty()) return;

    // В гонке преследования сортируем по времени финиша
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

        // В гонке преследования больше очков
        results[i]->calculatePoints(60);
    }
}

void PursuitRace::printRaceInfo() const {
    Race::printRaceInfo();
    std::cout << "\nPursuit Race Specifics:" << std::endl;
    if (qualifyingRace) {
        std::cout << "Qualifying race: " << qualifyingRace->getRaceName() << std::endl;
        std::cout << "Number of starters: " << qualifyingRace->getPursuitQualifiers().size() << std::endl;
    }
    else {
        std::cout << "No qualifying race set!" << std::endl;
    }
    std::cout << "Start type: Pursuit (handicap start)" << std::endl;
    std::cout << "Shooting order: Prone, Prone, Standing, Standing" << std::endl;
}

std::string PursuitRace::toString() const {
    std::ostringstream oss;
    oss << Race::toString() << ","
        << (qualifyingRace ? qualifyingRace->getRaceId() : "NULL") << ",Pursuit";
    return oss.str();
}

// Специфичные методы
void PursuitRace::calculateStartIntervals() {
    if (!qualifyingRace) return;

    startIntervals.clear();
    auto qualifiers = qualifyingRace->getPursuitQualifiers();

    if (qualifiers.empty()) {
        throw std::runtime_error("No qualifiers from sprint race");
    }

    // Берем время победителя спринта как базовое
    double winnerTime = qualifiers[0]->getTotalTime();

    for (size_t i = 0; i < qualifiers.size(); ++i) {
        if (qualifiers[i]) {
            double timeDiff = qualifiers[i]->getTotalTime() - winnerTime;
            int interval = static_cast<int>(timeDiff * 60); // Переводим в секунды
            startIntervals.push_back(interval);
        }
    }
}

void PursuitRace::simulatePursuitRace() {
    if (!qualifyingRace) {
        throw std::runtime_error("No qualifying race set");
    }

    auto qualifiers = qualifyingRace->getPursuitQualifiers();
    if (qualifiers.empty()) {
        throw std::runtime_error("No qualifiers from sprint race");
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> timeVar(0.95, 1.05);
    std::uniform_real_distribution<> windEffect(0.0, weather.getShootingPenalty());

    // Очищаем текущие результаты
    results.clear();

    for (size_t i = 0; i < qualifiers.size(); ++i) {
        auto qualResult = qualifiers[i];
        if (!qualResult || !qualResult->getAthlete()) continue;

        auto athlete = qualResult->getAthlete();

        // Создаем новый результат для гонки преследования
        auto pursuitResult = std::make_shared<Result>(athlete, athlete->getBibNumber());

        // Стартовый интервал
        int startInterval = (i < startIntervals.size()) ? startIntervals[i] : 0;

        // Симуляция времени на лыжах
        double baseTime = athlete->simulateRaceTime(distance) * 0.95; // Быстрее в преследовании
        double weatherEffect = 1.0 + (weather.getTemperature() + 15) * 0.003;
        double skiTime = baseTime * timeVar(gen) * weatherEffect;
        pursuitResult->setSkiTime(skiTime);

        // Симуляция стрельбы (20 выстрелов)
        int totalMisses = 0;
        std::vector<int> shootingResults;

        for (int stage = 0; stage < 4; ++stage) {
            bool isProne = (stage < 2); // Первые 2 этапа - лежа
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

        pursuitResult->setShootingResults(shootingResults);

        // Время на стрельбу (быстрее в преследовании - 2 сек на выстрел)
        double shootingTime = shootingResults.size() * 2.0;
        pursuitResult->setShootingTime(shootingTime);

        // Штрафные круги (150 секунд каждый)
        int penaltyLoops = totalMisses;
        pursuitResult->setPenaltyLoops(penaltyLoops);
        double penaltyTime = penaltyLoops * 2.5; // 150 сек = 2.5 мин

        // Общее время финиша = время гонки + стартовый интервал
        double raceTime = skiTime + shootingTime + penaltyTime;
        double finishTime = raceTime + (startInterval / 60.0); // Стартовый интервал в минутах

        pursuitResult->setTotalTime(finishTime);

        // Добавляем результат
        results.push_back(pursuitResult);
    }
}

// Статический метод
PursuitRace PursuitRace::createFromSprint(std::shared_ptr<SprintRace> sprint,
    const std::string& newId) {
    if (!sprint) {
        throw std::invalid_argument("Sprint race cannot be null");
    }

    std::string pursuitId = newId.empty() ?
        sprint->getRaceId() + "_PUR" : newId;

    PursuitRace pursuit(
        pursuitId,
        sprint->getRaceName() + " (Pursuit)",
        sprint->getDate(),
        sprint->getLocation(),
        sprint->getDistance() * 1.2, // Преследование обычно длиннее
        sprint
    );

    pursuit.setWeather(sprint->getWeather());
    return pursuit;
}