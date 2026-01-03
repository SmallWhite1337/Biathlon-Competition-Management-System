#include "Person.h"
#include <ctime>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <chrono>

// Безопасная версия для получения текущего года
int getCurrentYear() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    // Используем безопасную версию localtime
#ifdef _MSC_VER
    std::tm localTime;
    localtime_s(&localTime, &time);
    return localTime.tm_year + 1900;
#else
    std::tm* localTime = std::localtime(&time);
    return localTime->tm_year + 1900;
#endif
}

// Конструктор по умолчанию
Person::Person()
    : name("Unknown"), surname("Unknown"), country("Unknown"),
    birthYear(2000), personId(generateId()) {
}

// Основной конструктор
Person::Person(const std::string& name, const std::string& surname,
    const std::string& country, int birthYear, const std::string& id)
    : name(name), surname(surname), country(country),
    birthYear(birthYear), personId(id.empty() ? generateId() : id) {

    // Валидация данных
    if (birthYear < 1900 || birthYear > getCurrentYear()) {
        throw std::invalid_argument("Invalid birth year");
    }
    if (name.empty() || surname.empty()) {
        throw std::invalid_argument("Name and surname cannot be empty");
    }
}

// Конструктор копирования
Person::Person(const Person& other)
    : name(other.name), surname(other.surname), country(other.country),
    birthYear(other.birthYear), personId(other.personId) {
}

// Деструктор
Person::~Person() {}

// Геттеры
std::string Person::getName() const { return name; }
std::string Person::getSurname() const { return surname; }
std::string Person::getCountry() const { return country; }
int Person::getBirthYear() const { return birthYear; }
std::string Person::getId() const { return personId; }

std::string Person::getFullName() const {
    return name + " " + surname;
}

int Person::getAge() const {
    return getCurrentYear() - birthYear;
}

// Сеттеры
void Person::setName(const std::string& name) {
    if (name.empty()) throw std::invalid_argument("Name cannot be empty");
    this->name = name;
}

void Person::setSurname(const std::string& surname) {
    if (surname.empty()) throw std::invalid_argument("Surname cannot be empty");
    this->surname = surname;
}

void Person::setCountry(const std::string& country) {
    if (country.empty()) throw std::invalid_argument("Country cannot be empty");
    this->country = country;
}

void Person::setBirthYear(int year) {
    if (year < 1900 || year > getCurrentYear()) {
        throw std::invalid_argument("Invalid birth year");
    }
    this->birthYear = year;
}

void Person::setId(const std::string& id) {
    if (!id.empty()) {
        this->personId = id;
    }
}

// Вывод информации
void Person::printInfo() const {
    std::cout << "Person Information:" << std::endl;
    std::cout << "ID: " << personId << std::endl;
    std::cout << "Name: " << getFullName() << std::endl;
    std::cout << "Country: " << country << std::endl;
    std::cout << "Birth Year: " << birthYear << " (Age: " << getAge() << ")" << std::endl;
}

void Person::printShortInfo() const {
    std::cout << getFullName() << " (" << country << ")";
}

std::string Person::toString() const {
    std::ostringstream oss;
    oss << personId << ","
        << name << ","
        << surname << ","
        << country << ","
        << birthYear;
    return oss.str();
}

// Статический метод генерации ID
std::string Person::generateId(const std::string& prefix) {
    static int counter = 1000;
    std::ostringstream oss;
    oss << prefix << "-" << std::setfill('0') << std::setw(4) << ++counter;
    return oss.str();
}

// Реализация перегрузки операторов сравнения (исправленная)
bool Person::operator==(const Person& other) const {
    return personId == other.personId;
}

bool Person::operator!=(const Person& other) const {
    return !(*this == other);
}

// Реализация дружественных операторов ввода/вывода
std::ostream& operator<<(std::ostream& os, const Person& person) {
    os << person.toString();
    return os;
}

std::istream& operator>>(std::istream& is, Person& person) {
    std::string line;
    if (std::getline(is, line)) {
        std::istringstream iss(line);
        std::string id, name, surname, country;
        int birthYear;
        char delimiter;

        // Используем getline для чтения полей, разделенных запятыми
        if (std::getline(iss, id, ',') &&
            std::getline(iss, name, ',') &&
            std::getline(iss, surname, ',') &&
            std::getline(iss, country, ',') &&
            (iss >> birthYear)) {

            // Создаем временный объект Person
            Person temp(name, surname, country, birthYear, id);
            person = temp;
        }
    }
    return is;
}