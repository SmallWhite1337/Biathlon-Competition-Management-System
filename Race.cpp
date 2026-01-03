#include "Race.h"
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <map>

using namespace std;

// Конструктор по умолчанию
Race::Race()
    : raceId("UNKNOWN"), raceName("Unknown Race"), date("1970-01-01"),
    location("Unknown"), distance(10.0), laps(5), shootingStages(4),
    isCompleted(false), discipline("Unknown") {
}

// Основной конструктор
Race::Race(const string& id, const string& name,
    const string& date, const string& location,
    double distance, int laps, int shootingStages,
    const string& discipline)
    : raceId(id), raceName(name), date(date), location(location),
    distance(distance), laps(laps), shootingStages(shootingStages),
    isCompleted(false), discipline(discipline) {

    if (distance <= 0) throw invalid_argument("Distance must be positive");
    if (laps <= 0) throw invalid_argument("Laps must be positive");
    if (shootingStages <= 0) throw invalid_argument("Shooting stages must be positive");
}

// Конструктор копирования
Race::Race(const Race& other)
    : raceId(other.raceId), raceName(other.raceName), date(other.date),
    location(other.location), distance(other.distance), laps(other.laps),
    shootingStages(other.shootingStages), weather(other.weather),
    results(other.results), isCompleted(other.isCompleted),
    discipline(other.discipline) {
}

// Деструктор
Race::~Race() {}

// Геттеры
string Race::getRaceId() const { return raceId; }
string Race::getRaceName() const { return raceName; }
string Race::getDate() const { return date; }
string Race::getLocation() const { return location; }
double Race::getDistance() const { return distance; }
int Race::getLaps() const { return laps; }
int Race::getShootingStages() const { return shootingStages; }
WeatherConditions Race::getWeather() const { return weather; }
const vector<shared_ptr<Result>>& Race::getResults() const { return results; }
bool Race::getIsCompleted() const { return isCompleted; }
string Race::getDiscipline() const { return discipline; }

// Поиск результатов
shared_ptr<Result> Race::getResultByBibNumber(int bibNumber) const {
    for (const auto& result : results) {
        if (result && result->getBibNumber() == bibNumber) {
            return result;
        }
    }
    return nullptr;
}

shared_ptr<Result> Race::getResultByRank(int rank) const {
    for (const auto& result : results) {
        if (result && result->getRank() == rank) {
            return result;
        }
    }
    return nullptr;
}

// Сеттеры
void Race::setRaceId(const string& id) { raceId = id; }
void Race::setRaceName(const string& name) { raceName = name; }
void Race::setDate(const string& date) { this->date = date; }
void Race::setLocation(const string& location) { this->location = location; }
void Race::setDistance(double dist) {
    if (dist <= 0) throw invalid_argument("Distance must be positive");
    distance = dist;
}
void Race::setLaps(int laps) {
    if (laps <= 0) throw invalid_argument("Laps must be positive");
    this->laps = laps;
}
void Race::setShootingStages(int stages) {
    if (stages <= 0) throw invalid_argument("Shooting stages must be positive");
    shootingStages = stages;
}
void Race::setWeather(const WeatherConditions& weather) { this->weather = weather; }
void Race::setIsCompleted(bool completed) { isCompleted = completed; }
void Race::setDiscipline(const string& discipline) { this->discipline = discipline; }

// Управление результатами
void Race::addResult(shared_ptr<Result> result) {
    if (!result) {
        throw invalid_argument("Result cannot be null");
    }

    // Проверяем, нет ли уже результата с таким номером
    for (const auto& existing : results) {
        if (existing && existing->getBibNumber() == result->getBibNumber()) {
            throw invalid_argument("Result with this bib number already exists");
        }
    }

    results.push_back(result);
}

void Race::removeResult(int bibNumber) {
    results.erase(remove_if(results.begin(), results.end(),
        [bibNumber](const shared_ptr<Result>& result) {
            return result && result->getBibNumber() == bibNumber;
        }), results.end());
}

void Race::clearResults() {
    results.clear();
}

// Виртуальные методы
void Race::startRace() {
    cout << "=== Starting Race ===" << endl;
    cout << "Race ID: " << raceId << endl;
    cout << "Race Name: " << raceName << endl;
    cout << "Location: " << location << endl;
    cout << "Date: " << date << endl;
    cout << "Distance: " << distance << " km" << endl;
    cout << "This is a generic race start. Override in derived classes for specific behavior." << endl;

    // Базовая реализация - просто помечаем как завершенную
    isCompleted = true;
    cout << "Race marked as completed." << endl;
}

void Race::calculateResults() {
    if (results.empty()) {
        cout << "No results to calculate." << endl;
        return;
    }

    cout << "Calculating results for " << results.size() << " participants..." << endl;

    // Сортируем результаты по времени
    sort(results.begin(), results.end(),
        [](const shared_ptr<Result>& a, const shared_ptr<Result>& b) {
            if (!a || !b) return false;
            return *a < *b;
        });

    // Присваиваем места
    int currentRank = 1;
    for (size_t i = 0; i < results.size(); ++i) {
        if (!results[i]) continue;

        // Дисквалифицированные получают последние места
        if (results[i]->isDisqualified()) {
            results[i]->setRank(9999);
        }
        else {
            results[i]->setRank(currentRank++);
        }

        // Рассчитываем очки
        results[i]->calculatePoints();
    }

    isCompleted = true;
    cout << "Results calculated. Race completed." << endl;
}

void Race::printRaceInfo() const {
    cout << "=== Race Information ===" << endl;
    cout << "ID: " << raceId << endl;
    cout << "Name: " << raceName << endl;
    cout << "Date: " << date << endl;
    cout << "Location: " << location << endl;
    cout << "Distance: " << distance << " km" << endl;
    cout << "Laps: " << laps << endl;
    cout << "Shooting Stages: " << shootingStages << endl;
    cout << "Discipline: " << discipline << endl;
    cout << "Status: " << (isCompleted ? "Completed" : "Not Started") << endl;
    cout << "Participants: " << results.size() << endl;

    weather.printInfo();
}

void Race::printResults() const {
    if (results.empty()) {
        cout << "No results available." << endl;
        return;
    }

    cout << "=== Race Results ===" << endl;
    cout << left << setw(4) << "Pos"
        << setw(8) << "Bib"
        << setw(20) << "Name"
        << setw(8) << "Country"
        << setw(10) << "Time"
        << setw(8) << "Shots"
        << setw(12) << "Penalty"
        << setw(8) << "Points"
        << endl;
    cout << string(80, '-') << endl;

    for (const auto& result : results) {
        if (!result || !result->getAthlete()) continue;

        auto athlete = result->getAthlete();
        cout << left << setw(4) << result->getRank()
            << setw(8) << result->getBibNumber()
            << setw(20) << (athlete->getFullName().size() > 19 ?
                athlete->getFullName().substr(0, 19) : athlete->getFullName())
            << setw(8) << (athlete->getCountry().size() > 7 ?
                athlete->getCountry().substr(0, 7) : athlete->getCountry())
            << setw(10) << fixed << setprecision(2) << result->getTotalTime()
            << setw(8) << result->getHits() << "/" << result->getTotalShots()
            << setw(12) << result->getPenaltyLoops()
            << setw(8) << result->getPointsEarned()
            << endl;
    }
}

// Статистика гонки
double Race::getAverageTime() const {
    if (results.empty()) return 0.0;

    double sum = 0.0;
    int count = 0;
    for (const auto& result : results) {
        if (result && !result->isDisqualified()) {
            sum += result->getTotalTime();
            count++;
        }
    }

    return count > 0 ? sum / count : 0.0;
}

double Race::getAverageShootingAccuracy() const {
    if (results.empty()) return 0.0;

    double sum = 0.0;
    int count = 0;
    for (const auto& result : results) {
        if (result && !result->isDisqualified()) {
            sum += result->getShootingAccuracy();
            count++;
        }
    }

    return count > 0 ? sum / count : 0.0;
}

map<string, int> Race::getCountryStatistics() const {
    map<string, int> stats;

    for (const auto& result : results) {
        if (result && result->getAthlete()) {
            string country = result->getAthlete()->getCountry();
            stats[country]++;
        }
    }

    return stats;
}

// Сериализация
string Race::toString() const {
    ostringstream oss;
    oss << raceId << ","
        << raceName << ","
        << date << ","
        << location << ","
        << distance << ","
        << laps << ","
        << shootingStages << ","
        << discipline << ","
        << (isCompleted ? "1" : "0") << ","
        << weather.toString();

    return oss.str();
}

// Перегрузка операторов
bool Race::operator==(const Race& other) const {
    return raceId == other.raceId;
}

bool Race::operator!=(const Race& other) const {
    return !(*this == other);
}

// Дружественные операторы ввода/вывода
ostream& operator<<(ostream& os, const Race& race) {
    os << race.toString();
    return os;
}

istream& operator>>(istream& is, Race& race) {
    string line;
    if (getline(is, line)) {
        istringstream iss(line);
        string token;
        vector<string> tokens;

        while (getline(iss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 10) {
            try {
                string id = tokens[0];
                string name = tokens[1];
                string date = tokens[2];
                string location = tokens[3];
                double distance = stod(tokens[4]);
                int laps = stoi(tokens[5]);
                int stages = stoi(tokens[6]);
                string discipline = tokens[7];
                bool completed = (tokens[8] == "1");

                // Создаем базовую гонку
                race = Race(id, name, date, location, distance, laps, stages, discipline);
                race.setIsCompleted(completed);

                // Парсим погоду (оставшиеся токены)
                if (tokens.size() > 9) {
                    string weatherStr = tokens[9];
                    istringstream weatherIss(weatherStr);
                    WeatherConditions weather;
                    weatherIss >> weather;
                    race.setWeather(weather);
                }

            }
            catch (...) {
                throw runtime_error("Error parsing Race data");
            }
        }
    }
    return is;
}