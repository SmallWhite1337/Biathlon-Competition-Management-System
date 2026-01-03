#include "Result.h"
#include <algorithm>
#include <numeric>
#include <sstream>
#include <stdexcept>

// Конструктор по умолчанию
Result::Result()
    : athlete(nullptr), bibNumber(0), totalTime(0.0), rank(0),
    pointsEarned(0), skiTime(0.0), shootingTime(0.0),
    penaltyLoops(0), disqualified(false) {
}

// Основной конструктор
Result::Result(std::shared_ptr<Athlete> athlete, int bibNumber)
    : athlete(athlete), bibNumber(bibNumber), totalTime(0.0), rank(0),
    pointsEarned(0), skiTime(0.0), shootingTime(0.0),
    penaltyLoops(0), disqualified(false) {

    if (!athlete) {
        throw std::invalid_argument("Athlete cannot be null");
    }
    if (bibNumber < 1) {
        throw std::invalid_argument("Bib number must be positive");
    }
}

// Геттеры
std::shared_ptr<Athlete> Result::getAthlete() const { return athlete; }
int Result::getBibNumber() const { return bibNumber; }
const std::vector<int>& Result::getShootingResults() const { return shootingResults; }
double Result::getTotalTime() const { return totalTime; }
int Result::getRank() const { return rank; }
int Result::getPointsEarned() const { return pointsEarned; }
double Result::getSkiTime() const { return skiTime; }
double Result::getShootingTime() const { return shootingTime; }
int Result::getPenaltyLoops() const { return penaltyLoops; }
bool Result::isDisqualified() const { return disqualified; }

// Статистика стрельбы
int Result::getTotalShots() const {
    return shootingResults.size();
}

int Result::getHits() const {
    return std::accumulate(shootingResults.begin(), shootingResults.end(), 0);
}

int Result::getMisses() const {
    return getTotalShots() - getHits();
}

double Result::getShootingAccuracy() const {
    int total = getTotalShots();
    if (total == 0) return 0.0;
    return static_cast<double>(getHits()) / total;
}

// Сеттеры
void Result::setShootingResults(const std::vector<int>& results) {
    for (int result : results) {
        if (result != 0 && result != 1) {
            throw std::invalid_argument("Shooting results must be 0 or 1");
        }
    }
    shootingResults = results;
}

void Result::addShootingResult(int result) {
    if (result != 0 && result != 1) {
        throw std::invalid_argument("Shooting result must be 0 or 1");
    }
    shootingResults.push_back(result);
}

void Result::setTotalTime(double time) {
    if (time < 0) throw std::invalid_argument("Time cannot be negative");
    totalTime = time;
}

void Result::setRank(int rank) {
    if (rank < 0) throw std::invalid_argument("Rank cannot be negative");
    this->rank = rank;
}

void Result::setPointsEarned(int points) {
    if (points < 0) throw std::invalid_argument("Points cannot be negative");
    pointsEarned = points;
}

void Result::setSkiTime(double time) {
    if (time < 0) throw std::invalid_argument("Ski time cannot be negative");
    skiTime = time;
}

void Result::setShootingTime(double time) {
    if (time < 0) throw std::invalid_argument("Shooting time cannot be negative");
    shootingTime = time;
}

void Result::setPenaltyLoops(int loops) {
    if (loops < 0) throw std::invalid_argument("Penalty loops cannot be negative");
    penaltyLoops = loops;
}

void Result::setDisqualified(bool disq) {
    disqualified = disq;
    if (disq) {
        totalTime = 9999.9; // Большое время для дисквалифицированных
        rank = 9999;
        pointsEarned = 0;
    }
}

// Методы
void Result::calculateTotalTime() {
    if (disqualified) {
        totalTime = 9999.9;
        return;
    }

    // Базовое время: время на лыжах + время на стрельбе
    totalTime = skiTime + shootingTime;

    // Добавляем время за штрафные круги (150 сек = 2.5 мин за круг)
    totalTime += penaltyLoops * 2.5;
}

void Result::calculatePoints(int maxPoints) {
    if (disqualified || rank == 0) {
        pointsEarned = 0;
        return;
    }

    // Формула начисления очков в биатлоне
    if (rank == 1) {
        pointsEarned = maxPoints; // 60 очков за первое место
    }
    else {
        // Уменьшаем очки в зависимости от места
        pointsEarned = std::max(0, maxPoints - (rank - 1) * 2);
    }
}

// Сериализация
std::string Result::toString() const {
    std::ostringstream oss;
    oss << (athlete ? athlete->getId() : "NULL") << ","
        << bibNumber << ","
        << totalTime << ","
        << rank << ","
        << pointsEarned << ","
        << skiTime << ","
        << shootingTime << ","
        << penaltyLoops << ","
        << (disqualified ? "1" : "0") << ",shooting:";

    for (size_t i = 0; i < shootingResults.size(); ++i) {
        if (i > 0) oss << ";";
        oss << shootingResults[i];
    }

    return oss.str();
}

// Перегрузка операторов сравнения
bool Result::operator<(const Result& other) const {
    if (disqualified && !other.disqualified) return false;
    if (!disqualified && other.disqualified) return true;
    return totalTime < other.totalTime;
}

bool Result::operator>(const Result& other) const {
    return other < *this;
}

bool Result::operator==(const Result& other) const {
    return athlete == other.athlete &&
        bibNumber == other.bibNumber &&
        std::abs(totalTime - other.totalTime) < 0.01;
}

bool Result::operator!=(const Result& other) const {
    return !(*this == other);
}

// Дружественные операторы ввода/вывода
std::ostream& operator<<(std::ostream& os, const Result& result) {
    os << result.toString();
    return os;
}

std::istream& operator>>(std::istream& is, Result& result) {
    std::string line;
    if (std::getline(is, line)) {
        std::istringstream iss(line);
        std::string token;
        std::vector<std::string> tokens;

        while (std::getline(iss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 10) {
            try {
                // Парсим основные поля
                // athlete будет установлен позже из Championship
                int bibNumber = std::stoi(tokens[1]);
                double totalTime = std::stod(tokens[2]);
                int rank = std::stoi(tokens[3]);
                int pointsEarned = std::stoi(tokens[4]);
                double skiTime = std::stod(tokens[5]);
                double shootingTime = std::stod(tokens[6]);
                int penaltyLoops = std::stoi(tokens[7]);
                bool disqualified = (tokens[8] == "1");

                // Парсим результаты стрельбы
                std::vector<int> shootingResults;
                if (tokens.size() > 10 && tokens[9] == "shooting:") {
                    std::string shootingStr = tokens[10];
                    std::istringstream shootingStream(shootingStr);
                    std::string shot;
                    while (std::getline(shootingStream, shot, ';')) {
                        if (!shot.empty()) {
                            shootingResults.push_back(std::stoi(shot));
                        }
                    }
                }

                // Устанавливаем значения
                result.bibNumber = bibNumber;
                result.totalTime = totalTime;
                result.rank = rank;
                result.pointsEarned = pointsEarned;
                result.skiTime = skiTime;
                result.shootingTime = shootingTime;
                result.penaltyLoops = penaltyLoops;
                result.disqualified = disqualified;
                result.shootingResults = shootingResults;

            }
            catch (...) {
                throw std::runtime_error("Error parsing Result data");
            }
        }
    }
    return is;
}