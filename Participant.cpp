#include "Participant.h"
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <iomanip>

// Конструктор по умолчанию
Participant::Participant()
    : Person(), bibNumber(0), gender(Gender::UNKNOWN),
    totalPoints(0), racesParticipated(0) {
}

// Основной конструктор
Participant::Participant(const std::string& name, const std::string& surname,
    const std::string& country, int birthYear,
    int bibNumber, Gender gender)
    : Person(name, surname, country, birthYear, generateId("PAR")),
    bibNumber(bibNumber), gender(gender), totalPoints(0), racesParticipated(0) {

    if (bibNumber < 1) {
        throw std::invalid_argument("Bib number must be positive");
    }
}

// Конструктор копирования
Participant::Participant(const Participant& other)
    : Person(other), bibNumber(other.bibNumber), gender(other.gender),
    totalPoints(other.totalPoints), racesParticipated(other.racesParticipated),
    raceHistory(other.raceHistory) {
}

// Деструктор
Participant::~Participant() {}

// Геттеры
int Participant::getBibNumber() const { return bibNumber; }
Gender Participant::getGender() const { return gender; }
int Participant::getTotalPoints() const { return totalPoints; }
int Participant::getRacesParticipated() const { return racesParticipated; }
const std::vector<std::string>& Participant::getRaceHistory() const { return raceHistory; }

std::string Participant::getGenderString() const {
    switch (gender) {
    case Gender::MALE: return "Male";
    case Gender::FEMALE: return "Female";
    default: return "Unknown";
    }
}

// Сеттеры
void Participant::setBibNumber(int number) {
    if (number < 1) {
        throw std::invalid_argument("Bib number must be positive");
    }
    bibNumber = number;
}

void Participant::setGender(Gender gender) {
    this->gender = gender;
}

void Participant::setTotalPoints(int points) {
    if (points < 0) {
        throw std::invalid_argument("Points cannot be negative");
    }
    totalPoints = points;
}

void Participant::addPoints(int points) {
    if (points < 0) {
        throw std::invalid_argument("Points to add cannot be negative");
    }
    totalPoints += points;
}

void Participant::resetPoints() {
    totalPoints = 0;
}

// Методы для управления историей гонок
void Participant::addRaceToHistory(const std::string& raceId) {
    // Проверяем, нет ли уже этой гонки в истории
    auto it = std::find(raceHistory.begin(), raceHistory.end(), raceId);
    if (it == raceHistory.end()) {
        raceHistory.push_back(raceId);
        racesParticipated++;
    }
}

bool Participant::hasParticipatedInRace(const std::string& raceId) const {
    return std::find(raceHistory.begin(), raceHistory.end(), raceId) != raceHistory.end();
}

void Participant::clearRaceHistory() {
    raceHistory.clear();
    racesParticipated = 0;
}

// Статистика
double Participant::getAveragePoints() const {
    if (racesParticipated == 0) return 0.0;
    return static_cast<double>(totalPoints) / racesParticipated;
}

// Переопределённые виртуальные методы
void Participant::printInfo() const {
    std::cout << "Participant Information:" << std::endl;
    std::cout << "ID: " << getId() << std::endl;
    std::cout << "Name: " << getFullName() << std::endl;
    std::cout << "Country: " << getCountry() << std::endl;
    std::cout << "Age: " << getAge() << std::endl;
    std::cout << "Bib Number: " << bibNumber << std::endl;
    std::cout << "Gender: " << getGenderString() << std::endl;
    std::cout << "Total Points: " << totalPoints << std::endl;
    std::cout << "Races Participated: " << racesParticipated << std::endl;
    std::cout << "Average Points: " << getAveragePoints() << std::endl;

    if (!raceHistory.empty()) {
        std::cout << "Race History (" << raceHistory.size() << " races):" << std::endl;
        for (const auto& raceId : raceHistory) {
            std::cout << "  - " << raceId << std::endl;
        }
    }
}

void Participant::printShortInfo() const {
    std::cout << "#" << bibNumber << " " << getFullName()
        << " (" << getCountry() << ") - " << totalPoints << " pts";
}

std::string Participant::toString() const {
    std::ostringstream oss;
    oss << Person::toString() << ","
        << bibNumber << ","
        << static_cast<int>(gender) << ","
        << totalPoints << ","
        << racesParticipated;

    // Добавляем историю гонок
    if (!raceHistory.empty()) {
        oss << ",";
        for (size_t i = 0; i < raceHistory.size(); ++i) {
            if (i > 0) oss << ";";
            oss << raceHistory[i];
        }
    }

    return oss.str();
}

// Перегрузка операторов
Participant& Participant::operator+=(int points) {
    addPoints(points);
    return *this;
}

Participant& Participant::operator-=(int points) {
    if (points > totalPoints) {
        throw std::invalid_argument("Cannot subtract more points than available");
    }
    totalPoints -= points;
    return *this;
}

bool Participant::operator<(const Participant& other) const {
    return totalPoints < other.totalPoints;
}

bool Participant::operator>(const Participant& other) const {
    return totalPoints > other.totalPoints;
}

// Реализация дружественных операторов ввода/вывода
std::ostream& operator<<(std::ostream& os, const Participant& participant) {
    os << participant.toString();
    return os;
}

std::istream& operator>>(std::istream& is, Participant& participant) {
    std::string line;
    if (std::getline(is, line)) {
        std::istringstream iss(line);
        std::string token;
        std::vector<std::string> tokens;

        // Разбиваем строку на части
        while (std::getline(iss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 7) {
            try {
                // Разбираем базовую информацию Person
                std::string id = tokens[0];
                std::string name = tokens[1];
                std::string surname = tokens[2];
                std::string country = tokens[3];
                int birthYear = std::stoi(tokens[4]);
                int bibNumber = std::stoi(tokens[5]);
                Gender gender = static_cast<Gender>(std::stoi(tokens[6]));

                // Создаем участника
                participant = Participant(name, surname, country, birthYear, bibNumber, gender);
                participant.setId(id);

                if (tokens.size() > 7) {
                    int totalPoints = std::stoi(tokens[7]);
                    participant.setTotalPoints(totalPoints);
                }

                // История гонок (если есть)
                if (tokens.size() > 8 && !tokens[8].empty()) {
                    std::string historyStr = tokens[8];
                    std::istringstream historyStream(historyStr);
                    std::string raceId;
                    while (std::getline(historyStream, raceId, ';')) {
                        if (!raceId.empty()) {
                            participant.addRaceToHistory(raceId);
                        }
                    }
                }
            }
            catch (const std::exception& e) {
                throw std::runtime_error("Error parsing Participant data: " + std::string(e.what()));
            }
        }
    }
    return is;
}