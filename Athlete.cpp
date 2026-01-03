#include "Athlete.h"
#include <cmath>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <random>

// Реализация методов ShootingStats
double ShootingStats::getProneAccuracy() const {
    if (proneAttempts == 0) return 0.0;
    return static_cast<double>(proneHits) / proneAttempts;
}

double ShootingStats::getStandingAccuracy() const {
    if (standingAttempts == 0) return 0.0;
    return static_cast<double>(standingHits) / standingAttempts;
}

double ShootingStats::getOverallAccuracy() const {
    int totalHits = proneHits + standingHits;
    int totalAttempts = proneAttempts + standingAttempts;
    if (totalAttempts == 0) return 0.0;
    return static_cast<double>(totalHits) / totalAttempts;
}

// Конструктор по умолчанию Athlete
Athlete::Athlete()
    : Participant(), skiSpeedRating(5.0), skiBrand("Unknown"),
    rifleModel("Unknown"), worldCupRank(0) {
    setId(generateId("ATH"));
}

// Основной конструктор Athlete
Athlete::Athlete(const std::string& name, const std::string& surname,
    const std::string& country, int birthYear,
    int bibNumber, Gender gender,
    double skiSpeedRating, const ShootingStats& stats,
    const std::string& skiBrand, const std::string& rifleModel)
    : Participant(name, surname, country, birthYear, bibNumber, gender),
    skiSpeedRating(skiSpeedRating), shootingStats(stats),
    skiBrand(skiBrand), rifleModel(rifleModel), worldCupRank(0) {

    setId(generateId("ATH"));

    if (skiSpeedRating < 0.0 || skiSpeedRating > 10.0) {
        throw std::invalid_argument("Ski speed rating must be between 0.0 and 10.0");
    }
}

// Конструктор копирования
Athlete::Athlete(const Athlete& other)
    : Participant(other), skiSpeedRating(other.skiSpeedRating),
    shootingStats(other.shootingStats), skiBrand(other.skiBrand),
    rifleModel(other.rifleModel), worldCupRank(other.worldCupRank),
    disciplinePoints(other.disciplinePoints) {
}

// Деструктор
Athlete::~Athlete() {}

// Геттеры
double Athlete::getSkiSpeedRating() const { return skiSpeedRating; }
ShootingStats Athlete::getShootingStats() const { return shootingStats; }
std::string Athlete::getSkiBrand() const { return skiBrand; }
std::string Athlete::getRifleModel() const { return rifleModel; }
int Athlete::getWorldCupRank() const { return worldCupRank; }

// Методы для работы со статистикой
double Athlete::getOverallShootingAccuracy() const {
    return shootingStats.getOverallAccuracy();
}

double Athlete::getProneShootingAccuracy() const {
    return shootingStats.getProneAccuracy();
}

double Athlete::getStandingShootingAccuracy() const {
    return shootingStats.getStandingAccuracy();
}

int Athlete::getPointsForDiscipline(const std::string& discipline) const {
    auto it = disciplinePoints.find(discipline);
    if (it != disciplinePoints.end()) {
        return it->second;
    }
    return 0;
}

const std::map<std::string, int>& Athlete::getAllDisciplinePoints() const {
    return disciplinePoints;
}

// Сеттеры
void Athlete::setSkiSpeedRating(double rating) {
    if (rating < 0.0 || rating > 10.0) {
        throw std::invalid_argument("Ski speed rating must be between 0.0 and 10.0");
    }
    skiSpeedRating = rating;
}

void Athlete::setShootingStats(const ShootingStats& stats) {
    shootingStats = stats;
}

void Athlete::updateShootingStats(int proneHits, int proneAttempts,
    int standingHits, int standingAttempts) {
    if (proneHits < 0 || proneAttempts < 0 ||
        standingHits < 0 || standingAttempts < 0 ||
        proneHits > proneAttempts || standingHits > standingAttempts) {
        throw std::invalid_argument("Invalid shooting stats");
    }

    shootingStats.proneHits += proneHits;
    shootingStats.proneAttempts += proneAttempts;
    shootingStats.standingHits += standingHits;
    shootingStats.standingAttempts += standingAttempts;
}

void Athlete::setSkiBrand(const std::string& brand) {
    skiBrand = brand;
}

void Athlete::setRifleModel(const std::string& model) {
    rifleModel = model;
}

void Athlete::setWorldCupRank(int rank) {
    if (rank < 0) {
        throw std::invalid_argument("Rank cannot be negative");
    }
    worldCupRank = rank;
}

void Athlete::addDisciplinePoints(const std::string& discipline, int points) {
    if (points < 0) {
        throw std::invalid_argument("Points cannot be negative");
    }
    disciplinePoints[discipline] += points;
    addPoints(points); // Добавляем и в общий зачёт
}

// Симуляция выступления
double Athlete::simulateShooting(int targets, bool isProne) const {
    double accuracy = isProne ? getProneShootingAccuracy() : getStandingShootingAccuracy();

    // Если нет статистики, используем среднее значение
    if (accuracy == 0.0) {
        accuracy = isProne ? 0.9 : 0.8; // Средняя точность для профессионалов
    }

    // Генератор случайных чисел
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    int hits = 0;
    for (int i = 0; i < targets; i++) {
        if (dis(gen) <= accuracy) {
            hits++;
        }
    }

    return static_cast<double>(hits) / targets;
}

double Athlete::simulateRaceTime(double distance) const {
    // Базовая скорость: 20 км/ч для рейтинга 5.0
    double baseSpeed = 20.0; // км/ч
    double speedMultiplier = skiSpeedRating / 5.0;

    // Расчетная скорость лыжника
    double speed = baseSpeed * speedMultiplier;

    // Время в часах = расстояние / скорость
    double timeHours = distance / speed;

    // Переводим в минуты
    return timeHours * 60.0;
}

// Переопределённые виртуальные методы
void Athlete::printInfo() const {
    std::cout << "=== Athlete Information ===" << std::endl;
    Participant::printInfo();
    std::cout << "\nBiathlon Specific Stats:" << std::endl;
    std::cout << "Ski Speed Rating: " << std::fixed << std::setprecision(1)
        << skiSpeedRating << "/10.0" << std::endl;
    std::cout << "Shooting Accuracy:" << std::endl;
    std::cout << "  Prone: " << std::fixed << std::setprecision(1)
        << (getProneShootingAccuracy() * 100) << "%" << std::endl;
    std::cout << "  Standing: " << std::fixed << std::setprecision(1)
        << (getStandingShootingAccuracy() * 100) << "%" << std::endl;
    std::cout << "  Overall: " << std::fixed << std::setprecision(1)
        << (getOverallShootingAccuracy() * 100) << "%" << std::endl;
    std::cout << "Equipment:" << std::endl;
    std::cout << "  Ski Brand: " << skiBrand << std::endl;
    std::cout << "  Rifle Model: " << rifleModel << std::endl;
    std::cout << "World Cup Rank: " << worldCupRank << std::endl;

    if (!disciplinePoints.empty()) {
        std::cout << "Discipline Points:" << std::endl;
        for (const auto& [discipline, points] : disciplinePoints) {
            std::cout << "  " << discipline << ": " << points << " pts" << std::endl;
        }
    }
    std::cout << "===========================" << std::endl;
}

void Athlete::printShortInfo() const {
    Participant::printShortInfo();
    std::cout << " [Ski: " << std::fixed << std::setprecision(1)
        << skiSpeedRating << ", Shoot: "
        << std::setprecision(1) << (getOverallShootingAccuracy() * 100)
        << "%]";
}

std::string Athlete::toString() const {
    std::ostringstream oss;
    oss << Participant::toString() << ","
        << std::fixed << std::setprecision(2) << skiSpeedRating << ","
        << shootingStats.proneHits << ":" << shootingStats.proneAttempts << ","
        << shootingStats.standingHits << ":" << shootingStats.standingAttempts << ","
        << skiBrand << ","
        << rifleModel << ","
        << worldCupRank;

    // Добавляем очки по дисциплинам
    if (!disciplinePoints.empty()) {
        oss << ",disciplines:";
        bool first = true;
        for (const auto& [discipline, points] : disciplinePoints) {
            if (!first) oss << ";";
            oss << discipline << "=" << points;
            first = false;
        }
    }

    return oss.str();
}

// Перегрузка операторов
Athlete& Athlete::operator++() {
    // Улучшаем навыки на 0.1
    skiSpeedRating = std::min(10.0, skiSpeedRating + 0.1);
    return *this;
}

Athlete Athlete::operator++(int) {
    Athlete temp = *this;
    ++(*this);
    return temp;
}

bool Athlete::operator==(const Athlete& other) const {
    return Participant::operator==(other) &&
        std::abs(skiSpeedRating - other.skiSpeedRating) < 0.01 &&
        getOverallShootingAccuracy() == other.getOverallShootingAccuracy();
}

// Дружественные операторы ввода/вывода
std::ostream& operator<<(std::ostream& os, const Athlete& athlete) {
    os << athlete.toString();
    return os;
}

std::istream& operator>>(std::istream& is, Athlete& athlete) {
    std::string line;
    if (std::getline(is, line)) {
        // Упрощённый парсинг для демонстрации
        // В реальном проекте нужен более надёжный парсер
        std::istringstream iss(line);
        std::vector<std::string> tokens;
        std::string token;

        while (std::getline(iss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 14) {
            // Парсим данные
            // (здесь должна быть полная реализация парсинга)
        }
    }
    return is;
}

// Дружественная функция для сравнения по скорости
bool compareBySpeed(const Athlete& a1, const Athlete& a2) {
    return a1.skiSpeedRating > a2.skiSpeedRating;
}

// Дружественная функция для тренировки
void trainAthlete(Athlete& athlete, double hours) {
    if (hours <= 0) {
        throw std::invalid_argument("Training hours must be positive");
    }

    // Тренировка улучшает навыки
    double speedImprovement = hours * 0.02; // 0.02 за час тренировки
    athlete.skiSpeedRating = std::min(10.0, athlete.skiSpeedRating + speedImprovement);

    // Улучшение стрельбы
    athlete.shootingStats.proneAttempts += static_cast<int>(hours * 50);
    athlete.shootingStats.proneHits += static_cast<int>(hours * 45); // 90% точности на тренировке
    athlete.shootingStats.standingAttempts += static_cast<int>(hours * 40);
    athlete.shootingStats.standingHits += static_cast<int>(hours * 32); // 80% точности
}

// Статический метод создания Athlete из Participant
Athlete Athlete::createFromParticipant(const Participant& participant,
    double skiSpeedRating) {
    ShootingStats defaultStats;
    defaultStats.proneAttempts = 100;
    defaultStats.proneHits = 90;
    defaultStats.standingAttempts = 100;
    defaultStats.standingHits = 80;

    Athlete athlete(participant.getName(), participant.getSurname(),
        participant.getCountry(), participant.getBirthYear(),
        participant.getBibNumber(), participant.getGender(),
        skiSpeedRating, defaultStats);

    athlete.setId(participant.getId());
    athlete.setTotalPoints(participant.getTotalPoints());

    return athlete;
}