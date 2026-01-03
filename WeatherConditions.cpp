#include "WeatherConditions.h"
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <vector>
#include <string>

using namespace std;

// Конструктор по умолчанию
WeatherConditions::WeatherConditions()
    : temperature(-5.0), windSpeed(2.0), windDirection(0),
    visibility(10.0), conditions("Sunny"), humidity(60) {
}

// Основной конструктор
WeatherConditions::WeatherConditions(double temp, double wind, int windDir,
    double vis, const std::string& cond, int hum)
    : temperature(temp), windSpeed(wind), windDirection(windDir),
    visibility(vis), conditions(cond), humidity(hum) {

    if (windSpeed < 0) throw invalid_argument("Wind speed cannot be negative");
    if (visibility < 0) throw invalid_argument("Visibility cannot be negative");
    if (humidity < 0 || humidity > 100) throw invalid_argument("Humidity must be 0-100%");
}

// Геттеры
double WeatherConditions::getTemperature() const { return temperature; }
double WeatherConditions::getWindSpeed() const { return windSpeed; }
int WeatherConditions::getWindDirection() const { return windDirection; }
double WeatherConditions::getVisibility() const { return visibility; }
string WeatherConditions::getConditions() const { return conditions; }
int WeatherConditions::getHumidity() const { return humidity; }

// Сеттеры
void WeatherConditions::setTemperature(double temp) { temperature = temp; }
void WeatherConditions::setWindSpeed(double wind) {
    if (wind < 0) throw invalid_argument("Wind speed cannot be negative");
    windSpeed = wind;
}
void WeatherConditions::setWindDirection(int dir) { windDirection = dir; }
void WeatherConditions::setVisibility(double vis) {
    if (vis < 0) throw invalid_argument("Visibility cannot be negative");
    visibility = vis;
}
void WeatherConditions::setConditions(const string& cond) { conditions = cond; }
void WeatherConditions::setHumidity(int hum) {
    if (hum < 0 || hum > 100) throw invalid_argument("Humidity must be 0-100%");
    humidity = hum;
}

// Методы
string WeatherConditions::toString() const {
    ostringstream oss;
    oss << temperature << "," << windSpeed << "," << windDirection << ","
        << visibility << "," << conditions << "," << humidity;
    return oss.str();
}

void WeatherConditions::printInfo() const {
    cout << "Weather Conditions:" << endl;
    cout << "  Temperature: " << temperature << "°C" << endl;
    cout << "  Wind: " << windSpeed << " m/s, direction: " << windDirection << "°" << endl;
    cout << "  Visibility: " << visibility << " km" << endl;
    cout << "  Conditions: " << conditions << endl;
    cout << "  Humidity: " << humidity << "%" << endl;
    cout << "  Shooting penalty: " << (getShootingPenalty() * 100) << "%" << endl;
}

double WeatherConditions::getShootingPenalty() const {
    double penalty = 0.0;

    // Штраф за ветер
    if (windSpeed > 5.0) penalty += 0.1;
    if (windSpeed > 10.0) penalty += 0.15;

    // Штраф за плохую видимость
    if (visibility < 5.0) penalty += 0.1;
    if (visibility < 2.0) penalty += 0.2;

    // Штраф за погодные условия
    if (conditions == "Snow") penalty += 0.15;
    if (conditions == "Fog") penalty += 0.25;
    if (conditions == "Heavy Snow") penalty += 0.3;

    // Штраф за низкую температуру
    if (temperature < -15.0) penalty += 0.1;

    return min(penalty, 0.8); // Максимальный штраф 80%
}

// Перегрузка операторов
bool WeatherConditions::operator==(const WeatherConditions& other) const {
    return abs(temperature - other.temperature) < 0.1 &&
        abs(windSpeed - other.windSpeed) < 0.1 &&
        windDirection == other.windDirection &&
        abs(visibility - other.visibility) < 0.1 &&
        conditions == other.conditions &&
        humidity == other.humidity;
}

bool WeatherConditions::operator!=(const WeatherConditions& other) const {
    return !(*this == other);
}

// Дружественные операторы ввода/вывода
ostream& operator<<(ostream& os, const WeatherConditions& weather) {
    os << weather.toString();
    return os;
}

istream& operator>>(istream& is, WeatherConditions& weather) {
    string line;
    if (getline(is, line)) {
        istringstream iss(line);
        string token;
        vector<string> tokens;

        while (getline(iss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 6) {
            try {
                double temp = stod(tokens[0]);
                double wind = stod(tokens[1]);
                int windDir = stoi(tokens[2]);
                double vis = stod(tokens[3]);
                string cond = tokens[4];
                int hum = stoi(tokens[5]);

                weather = WeatherConditions(temp, wind, windDir, vis, cond, hum);
            }
            catch (...) {
                throw runtime_error("Error parsing WeatherConditions");
            }
        }
    }
    return is;
}