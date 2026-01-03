#include "MassStartRace.h"
#include <algorithm>
#include <random>

// Конструктор по умолчанию
MassStartRace::MassStartRace()
    : Race(), startLineWidth(50), qualificationThreshold(25) {
    discipline = "Mass Start";
    shootingStages = 4; // 2 лежа, 2 стоя
    laps = 5;
}

// Основной конструктор
MassStartRace::MassStartRace(const std::string& id, const std::string& name,
    const std::string& date, const std::string& location,
    double distance, int qualificationThreshold)
    : Race(id, name, date, location, distance, 5, 4, "Mass Start"),
    startLineWidth(50), qualificationThreshold(qualificationThreshold) {
}

// Геттеры
int MassStartRace::getStartLineWidth() const { return startLineWidth; }
int MassStartRace::getQualificationThreshold() const { return qualificationThreshold; }

// Сеттеры
void MassStartRace::setStartLineWidth(int width) {
    if (width < 10) throw std::invalid_argument("Start line width must be at least 10m");
    startLineWidth = width;
}

void MassStartRace::setQualificationThreshold(int threshold) {
    if (threshold < 1) throw std::invalid_argument("Qualification threshold must be positive");
    qualificationThreshold = threshold;
}

// Переопределенные виртуальные методы
void MassStartRace::startRace() {
    if (isCompleted) {
        throw std::runtime_error("Race has already been completed");
    }

    std::cout << "Starting Mass Start Race: " << raceName << std::endl;
    std::cout << "Distance: " << distance << " km" << std::endl;
    std::cout << "Start line width: " << startLineWidth << " meters" << std::endl;
    std::cout << "Qualification threshold: Top " << qualificationThreshold
        << " in World Cup" << std::endl;

    simulateMassStartRace();
    calculateResults();
    isCompleted = true;

    std::cout << "Mass start race completed!" << std::endl;
}

void MassStartRace::calculateResults() {
    if (results.empty()) return;

    // Сортируем по времени финиша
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

        // В масс-старте больше очков
        results[i]->calculatePoints(60);
    }
}

void MassStartRace::printRaceInfo() const {
    Race::printRaceInfo();
    std::cout << "\nMass Start Race Specifics:" << std::endl;
    std::cout << "Start line width: " << startLineWidth << " meters" << std::endl;
    std::cout << "Qualification: Top " << qualificationThreshold
        << " in World Cup rankings" << std::endl;
    std::cout << "Start type: All athletes start simultaneously" << std::endl;
    std::cout << "Shooting order: Prone, Prone, Standing, Standing" << std::endl;
}

std::string MassStartRace::toString() const {
    std::ostringstream oss;
    oss << Race::toString() << ","
        << startLineWidth << ","
        << qualificationThreshold << ",MassStart";
    return oss.str();
}

// Специфичные методы
void MassStartRace::simulateMassStartRace() {
    if (results.empty()) {
        throw std::runtime_error("No participants registered for the race");
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> timeVar(0.92, 1.08); // Больше вариаций из-за масс-старта
    std::uniform_real_distribution<> windEffect(0.0, weather.getShootingPenalty());
    std::uniform_real_distribution<> startPosEffect(0.98, 1.02); // Эффект позиции на старте

    for (auto& result : results) {
        if (!result || !result->getAthlete()) continue;

        auto athlete = result->getAthlete();

        // Симуляция времени на лыжах с учетом масс-старта
        double baseTime = athlete->simulateRaceTime(distance);
        double weatherEffect = 1.0 + (weather.getTemperature() + 10) * 0.004;
        double startPosition = startPosEffect(gen); // Удача со стартовой позицией
        double skiTime = baseTime * timeVar(gen) * weatherEffect * startPosition;
        result->setSkiTime(skiTime);

        // Симуляция стрельбы (20 выстрелов) с учетом давления масс-старта
        int totalMisses = 0;
        std::vector<int> shootingResults;

        for (int stage = 0; stage < 4; ++stage) {
            bool isProne = (stage < 2);
            double accuracy = isProne ?
                athlete->getProneShootingAccuracy() :
                athlete->getStandingShootingAccuracy();

            // В масс-старте больше давления = меньше точность
            double pressurePenalty = 0.05 * (stage + 1); // Увеличивается с каждым рубежом
            accuracy = std::max(0.0, accuracy - windEffect(gen) - pressurePenalty);

            for (int shot = 0; shot < 5; ++shot) {
                std::uniform_real_distribution<> hitDist(0.0, 1.0);
                bool hit = hitDist(gen) <= accuracy;
                shootingResults.push_back(hit ? 1 : 0);
                if (!hit) totalMisses++;
            }
        }

        result->setShootingResults(shootingResults);

        // Время на стрельбу (масс-старт - быстрее перезарядка)
        double shootingTime = shootingResults.size() * 1.8;
        result->setShootingTime(shootingTime);

        // Штрафные круги
        int penaltyLoops = totalMisses;
        result->setPenaltyLoops(penaltyLoops);
        double penaltyTime = penaltyLoops * 2.5;

        // Общее время
        double totalTime = skiTime + shootingTime + penaltyTime;
        result->setTotalTime(totalTime);
    }
}

bool MassStartRace::isAthleteQualified(std::shared_ptr<Athlete> athlete, int worldCupRank) const {
    if (!athlete) return false;

    // Квалифицируются только топ-N в общем зачете Кубка мира
    return worldCupRank <= qualificationThreshold && worldCupRank > 0;
}

// Статический метод
MassStartRace MassStartRace::createFromBase(const Race& baseRace, int qualification) {
    MassStartRace massStart(
        baseRace.getRaceId() + "_MASS",
        baseRace.getRaceName() + " (Mass Start)",
        baseRace.getDate(),
        baseRace.getLocation(),
        baseRace.getDistance(),
        qualification
    );
    massStart.setWeather(baseRace.getWeather());
    return massStart;
}