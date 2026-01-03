#ifndef WEATHERCONDITIONS_H
#define WEATHERCONDITIONS_H

#include <iostream>
#include <string>

class WeatherConditions {
private:
    double temperature;      // Температура в градусах Цельсия
    double windSpeed;        // Скорость ветра в м/с
    int windDirection;       // Направление ветра (градусы)
    double visibility;       // Видимость в км
    std::string conditions;  // Условия ("Sunny", "Snow", "Fog", etc.)
    int humidity;           // Влажность в %

public:
    // Конструкторы
    WeatherConditions();
    WeatherConditions(double temp, double wind, int windDir,
        double vis, const std::string& cond, int hum);

    // Геттеры
    double getTemperature() const;
    double getWindSpeed() const;
    int getWindDirection() const;
    double getVisibility() const;
    std::string getConditions() const;
    int getHumidity() const;

    // Сеттеры
    void setTemperature(double temp);
    void setWindSpeed(double wind);
    void setWindDirection(int dir);
    void setVisibility(double vis);
    void setConditions(const std::string& cond);
    void setHumidity(int hum);

    // Методы
    std::string toString() const;
    void printInfo() const;

    // Влияние на стрельбу
    double getShootingPenalty() const; // Штраф к точности (0.0 - 1.0)

    // Перегрузка операторов
    bool operator==(const WeatherConditions& other) const;
    bool operator!=(const WeatherConditions& other) const;

    // Дружественные операторы ввода/вывода
    friend std::ostream& operator<<(std::ostream& os, const WeatherConditions& weather);
    friend std::istream& operator>>(std::istream& is, WeatherConditions& weather);
};

#endif // WEATHERCONDITIONS_H