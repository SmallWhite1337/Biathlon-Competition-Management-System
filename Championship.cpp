#include "Championship.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include <functional>
#include <cctype>

using namespace std;

// Конструктор по умолчанию
Championship::Championship()
    : title("Unknown Championship"), season("2024/2025"),
    location("Unknown"), startDate("2024-11-01"), endDate("2025-03-31"),
    overallRanking([](const shared_ptr<Athlete>& a, const shared_ptr<Athlete>& b) {
    return a->getTotalPoints() > b->getTotalPoints();
        }),
    nationRanking([](const shared_ptr<Athlete>& a, const shared_ptr<Athlete>& b) {
    return a->getTotalPoints() > b->getTotalPoints();
        }) {
}

// Основной конструктор
Championship::Championship(const string& title, const string& season,
    const string& location, const string& startDate,
    const string& endDate)
    : title(title), season(season), location(location),
    startDate(startDate), endDate(endDate),
    overallRanking([](const shared_ptr<Athlete>& a, const shared_ptr<Athlete>& b) {
    return a->getTotalPoints() > b->getTotalPoints();
        }),
    nationRanking([](const shared_ptr<Athlete>& a, const shared_ptr<Athlete>& b) {
    return a->getTotalPoints() > b->getTotalPoints();
        }) {
}

// Геттеры
string Championship::getTitle() const { return title; }
string Championship::getSeason() const { return season; }
string Championship::getLocation() const { return location; }
string Championship::getStartDate() const { return startDate; }
string Championship::getEndDate() const { return endDate; }

// Управление спортсменами
void Championship::registerAthlete(shared_ptr<Athlete> athlete) {
    if (!athlete) {
        throw invalid_argument("Athlete cannot be null");
    }

    int bibNumber = athlete->getBibNumber();
    if (athletes.find(bibNumber) != athletes.end()) {
        throw DuplicateAthleteException(bibNumber);
    }

    athletes[bibNumber] = athlete;
    overallRanking.add(athlete);
}

void Championship::unregisterAthlete(int bibNumber) {
    auto it = athletes.find(bibNumber);
    if (it != athletes.end()) {
        overallRanking.remove(it->second);
        athletes.erase(it);
    }
}

shared_ptr<Athlete> Championship::getAthleteByBibNumber(int bibNumber) const {
    auto it = athletes.find(bibNumber);
    return it != athletes.end() ? it->second : nullptr;
}

shared_ptr<Athlete> Championship::getAthleteById(const string& id) const {
    for (const auto& [bib, athlete] : athletes) {
        if (athlete->getId() == id) {
            return athlete;
        }
    }
    return nullptr;
}

vector<shared_ptr<Athlete>> Championship::getAthletesByCountry(const string& country) const {
    vector<shared_ptr<Athlete>> result;

    for (const auto& [bib, athlete] : athletes) {
        if (athlete->getCountry() == country) {
            result.push_back(athlete);
        }
    }

    return result;
}

const map<int, shared_ptr<Athlete>>& Championship::getAllAthletes() const {
    return athletes;
}

// Управление гонками
void Championship::addRace(shared_ptr<Race> race) {
    if (!race) {
        throw invalid_argument("Race cannot be null");
    }

    // Проверяем, нет ли уже гонки с таким ID
    for (const auto& existing : races) {
        if (existing && existing->getRaceId() == race->getRaceId()) {
            throw DuplicateRaceException(race->getRaceId());
        }
    }

    races.push_back(race);
}

void Championship::removeRace(const string& raceId) {
    races.erase(remove_if(races.begin(), races.end(),
        [&raceId](const shared_ptr<Race>& race) {
            return race && race->getRaceId() == raceId;
        }), races.end());
}

shared_ptr<Race> Championship::getRaceById(const string& raceId) const {
    for (const auto& race : races) {
        if (race && race->getRaceId() == raceId) {
            return race;
        }
    }
    return nullptr;
}

vector<shared_ptr<Race>> Championship::getRacesByDiscipline(const string& discipline) const {
    vector<shared_ptr<Race>> result;

    for (const auto& race : races) {
        if (race && race->getDiscipline() == discipline) {
            result.push_back(race);
        }
    }

    return result;
}

const vector<shared_ptr<Race>>& Championship::getAllRaces() const {
    return races;
}

// Обновление статистики
void Championship::updateOverallStandings() {
    // Сбрасываем очки всех спортсменов
    for (auto& [bib, athlete] : athletes) {
        athlete->resetPoints();
    }

    // Суммируем очки из всех завершенных гонок
    for (const auto& race : races) {
        if (race && race->getIsCompleted()) {
            for (const auto& result : race->getResults()) {
                if (result && result->getAthlete()) {
                    auto athlete = result->getAthlete();
                    athlete->addPoints(result->getPointsEarned());

                    // Добавляем гонку в историю
                    athlete->addRaceToHistory(race->getRaceId());

                    // Обновляем очки по дисциплинам
                    athlete->addDisciplinePoints(race->getDiscipline(), result->getPointsEarned());
                }
            }
        }
    }

    // Обновляем рейтинг
    overallRanking.sort();
}

void Championship::updateNationStandings() {
    nationPoints.clear();

    // Суммируем очки по странам
    for (const auto& [bib, athlete] : athletes) {
        nationPoints[athlete->getCountry()] += athlete->getTotalPoints();
    }
}

void Championship::updateDisciplineStandings() {
    disciplineRankings.clear();

    // Для каждой дисциплины создаем свой рейтинг
    vector<string> disciplines = { "Sprint", "Individual", "Pursuit", "Mass Start" };

    for (const auto& discipline : disciplines) {
        RankingList<Athlete> ranking([](const shared_ptr<Athlete>& a, const shared_ptr<Athlete>& b) {
            return a->getTotalPoints() > b->getTotalPoints();
            });

        for (const auto& [bib, athlete] : athletes) {
            int points = athlete->getPointsForDiscipline(discipline);
            if (points > 0) {
                ranking.add(athlete);
            }
        }

        disciplineRankings[discipline] = ranking;
    }
}

// Поиск и фильтрация
vector<shared_ptr<Athlete>> Championship::searchAthletes(const string& keyword) const {
    vector<shared_ptr<Athlete>> result;

    string keywordLower = keyword;
    transform(keywordLower.begin(), keywordLower.end(), keywordLower.begin(), ::tolower);

    for (const auto& [bib, athlete] : athletes) {
        string searchStr = athlete->getFullName() + " " + athlete->getCountry();
        transform(searchStr.begin(), searchStr.end(), searchStr.begin(), ::tolower);

        if (searchStr.find(keywordLower) != string::npos) {
            result.push_back(athlete);
        }
    }

    return result;
}

vector<shared_ptr<Race>> Championship::searchRaces(const string& keyword) const {
    vector<shared_ptr<Race>> result;

    string keywordLower = keyword;
    transform(keywordLower.begin(), keywordLower.end(), keywordLower.begin(), ::tolower);

    for (const auto& race : races) {
        if (!race) continue;

        string searchStr = race->getRaceName() + " " + race->getLocation() + " " + race->getDiscipline();
        transform(searchStr.begin(), searchStr.end(), searchStr.begin(), ::tolower);

        if (searchStr.find(keywordLower) != string::npos) {
            result.push_back(race);
        }
    }

    return result;
}

// Статистика
void Championship::printOverallStandings(int topN) const {
    cout << "\n=== " << title << " - Overall Standings (Top " << topN << ") ===" << endl;
    cout << left << setw(4) << "Pos"
        << setw(8) << "Bib"
        << setw(25) << "Name"
        << setw(10) << "Country"
        << setw(10) << "Points"
        << setw(8) << "Races"
        << setw(12) << "Avg Points"
        << endl;
    cout << string(75, '-') << endl;

    int position = 1;
    auto topAthletes = overallRanking.getTopN(topN);

    // Исправление: явное преобразование size_t в int
    int n = static_cast<int>(min(static_cast<size_t>(topN), topAthletes.size()));

    for (int i = 0; i < n; ++i) {
        auto athlete = topAthletes[i];
        if (!athlete) continue;

        cout << left << setw(4) << position++
            << setw(8) << athlete->getBibNumber()
            << setw(25) << (athlete->getFullName().size() > 24 ?
                athlete->getFullName().substr(0, 24) : athlete->getFullName())
            << setw(10) << (athlete->getCountry().size() > 9 ?
                athlete->getCountry().substr(0, 9) : athlete->getCountry())
            << setw(10) << athlete->getTotalPoints()
            << setw(8) << athlete->getRacesParticipated()
            << setw(12) << fixed << setprecision(1) << athlete->getAveragePoints()
            << endl;
    }
}

void Championship::printNationStandings() const {
    cout << "\n=== " << title << " - Nation Cup Standings ===" << endl;
    cout << left << setw(4) << "Pos"
        << setw(15) << "Country"
        << setw(10) << "Points"
        << setw(10) << "Athletes"
        << endl;
    cout << string(40, '-') << endl;

    // Сортируем страны по очкам
    vector<pair<string, int>> sortedNations(nationPoints.begin(), nationPoints.end());
    sort(sortedNations.begin(), sortedNations.end(),
        [](const auto& a, const auto& b) { return a.second > b.second; });

    int position = 1;
    for (const auto& [country, points] : sortedNations) {
        // Исправление: явное преобразование size_t в int
        int athleteCount = static_cast<int>(getAthletesByCountry(country).size());

        cout << left << setw(4) << position++
            << setw(15) << (country.size() > 14 ? country.substr(0, 14) : country)
            << setw(10) << points
            << setw(10) << athleteCount
            << endl;
    }
}

void Championship::printDisciplineStandings(const string& discipline) const {
    auto it = disciplineRankings.find(discipline);
    if (it == disciplineRankings.end()) {
        cout << "No standings available for discipline: " << discipline << endl;
        return;
    }

    cout << "\n=== " << title << " - " << discipline << " Standings ===" << endl;
    cout << left << setw(4) << "Pos"
        << setw(8) << "Bib"
        << setw(25) << "Name"
        << setw(10) << "Country"
        << setw(10) << "Points"
        << endl;
    cout << string(60, '-') << endl;

    const auto& ranking = it->second;
    int position = 1;
    for (const auto& athlete : ranking) {
        if (!athlete) continue;

        int points = athlete->getPointsForDiscipline(discipline);
        cout << left << setw(4) << position++
            << setw(8) << athlete->getBibNumber()
            << setw(25) << (athlete->getFullName().size() > 24 ?
                athlete->getFullName().substr(0, 24) : athlete->getFullName())
            << setw(10) << (athlete->getCountry().size() > 9 ?
                athlete->getCountry().substr(0, 9) : athlete->getCountry())
            << setw(10) << points
            << endl;
    }
}

void Championship::printChampionshipInfo() const {
    cout << "=== Championship Information ===" << endl;
    cout << "Title: " << title << endl;
    cout << "Season: " << season << endl;
    cout << "Location: " << location << endl;
    cout << "Dates: " << startDate << " to " << endDate << endl;
    cout << "Number of athletes: " << athletes.size() << endl;
    cout << "Number of races: " << races.size() << endl;

    int completedRaces = 0;
    for (const auto& race : races) {
        if (race && race->getIsCompleted()) {
            completedRaces++;
        }
    }
    cout << "Completed races: " << completedRaces << endl;
}

// Рейтинги
const RankingList<Athlete>& Championship::getOverallRanking() const {
    return overallRanking;
}

const RankingList<Athlete>& Championship::getNationRanking() const {
    return nationRanking;
}

const RankingList<Athlete>& Championship::getDisciplineRanking(const string& discipline) const {
    static RankingList<Athlete> emptyRanking(nullptr);
    auto it = disciplineRankings.find(discipline);
    return it != disciplineRankings.end() ? it->second : emptyRanking;
}

// Сериализация
void Championship::saveToFile(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Cannot open file for writing: " + filename);
    }

    try {
        // Сохраняем заголовок чемпионата
        file << "CHAMPIONSHIP," << title << "," << season << ","
            << location << "," << startDate << "," << endDate << "\n";

        // Сохраняем спортсменов
        file << "ATHLETES," << athletes.size() << "\n";
        for (const auto& [bib, athlete] : athletes) {
            file << athlete->toString() << "\n";
        }

        // Сохраняем гонки
        file << "RACES," << races.size() << "\n";
        for (const auto& race : races) {
            if (race) {
                file << race->toString() << "\n";
            }
        }

        file.close();
        cout << "Championship saved to " << filename << endl;

    }
    catch (const exception& e) {
        file.close();
        throw runtime_error("Error saving championship: " + string(e.what()));
    }
}

void Championship::loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Cannot open file for reading: " + filename);
    }

    try {
        // Очищаем текущие данные
        athletes.clear();
        races.clear();
        overallRanking = RankingList<Athlete>(nullptr);
        disciplineRankings.clear();

        string line;
        string section;
        int count = 0;

        while (getline(file, line)) {
            istringstream iss(line);
            string token;
            getline(iss, token, ',');

            if (token == "CHAMPIONSHIP") {
                // Загружаем заголовок
                getline(iss, title, ',');
                getline(iss, season, ',');
                getline(iss, location, ',');
                getline(iss, startDate, ',');
                getline(iss, endDate, ',');
            }
            else if (token == "ATHLETES") {
                getline(iss, token, ',');
                count = stoi(token);
                section = "ATHLETES";
            }
            else if (token == "RACES") {
                getline(iss, token, ',');
                count = stoi(token);
                section = "RACES";
            }
            else if (section == "ATHLETES" && count > 0) {
                // Загружаем спортсмена
                // Пока пропускаем сложный парсинг
                count--;
            }
            else if (section == "RACES" && count > 0) {
                // Загружаем гонку
                // Пока пропускаем сложный парсинг
                count--;
            }
        }

        file.close();
        cout << "Championship loaded from " << filename << endl;

    }
    catch (const exception& e) {
        file.close();
        throw runtime_error("Error loading championship: " + string(e.what()));
    }
}