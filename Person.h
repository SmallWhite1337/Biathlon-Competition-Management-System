#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
#include <memory>
#include <sstream>
#include <iomanip>

// Базовый класс для всех персон в системе
class Person {
protected:
    std::string name;           // Имя
    std::string surname;        // Фамилия
    std::string country;        // Страна
    int birthYear;              // Год рождения
    std::string personId;       // Уникальный идентификатор

public:
    // Конструкторы
    Person();
    Person(const std::string& name, const std::string& surname,
        const std::string& country, int birthYear, const std::string& id);
    Person(const Person& other); // Конструктор копирования
    virtual ~Person();

    // Геттеры
    std::string getName() const;
    std::string getSurname() const;
    std::string getFullName() const;
    std::string getCountry() const;
    int getBirthYear() const;
    std::string getId() const;
    int getAge() const; // Рассчитывает возраст (на основе текущего года)

    // Сеттеры
    void setName(const std::string& name);
    void setSurname(const std::string& surname);
    void setCountry(const std::string& country);
    void setBirthYear(int year);
    void setId(const std::string& id);

    // Виртуальные методы
    virtual void printInfo() const;  // Вывод информации о персоне
    virtual void printShortInfo() const; // Краткая информация
    virtual std::string toString() const; // Сериализация в строку

    // Статические методы
    static std::string generateId(const std::string& prefix = "P");

    // Перегрузка операторов
    bool operator==(const Person& other) const;
    bool operator!=(const Person& other) const;
};

// Декларации дружественных операторов вне класса
std::ostream& operator<<(std::ostream& os, const Person& person);
std::istream& operator>>(std::istream& is, Person& person);

#endif // PERSON_H