#ifndef CHAMPIONSHIP_H
#define CHAMPIONSHIP_H

#include "Race.h"
#include "IndividualRace.h"
#include "SprintRace.h"
#include "PursuitRace.h"
#include "MassStartRace.h"
#include "Athlete.h"
#include <map>
#include <vector>
#include <memory>
#include <string>
#include <algorithm>
#include <functional>

// Шаблонный класс для рейтинга
template<typename T>
class RankingList {
private:
    std::vector<std::shared_ptr<T>> items;
    std::function<bool(const std::shared_ptr<T>&, const std::shared_ptr<T>&)> comparator;

public:
    RankingList(std::function<bool(const std::shared_ptr<T>&, const std::shared_ptr<T>&)> comp = nullptr)
        : comparator(comp) {
    }

    void add(std::shared_ptr<T> item) {
        items.push_back(item);
        if (comparator) {
            std::sort(items.begin(), items.end(), comparator);
        }
    }

    void remove(std::shared_ptr<T> item) {
        items.erase(std::remove(items.begin(), items.end(), item), items.end());
    }

    void sort() {
        if (comparator) {
            std::sort(items.begin(), items.end(), comparator);
        }
    }

    void sortBy(std::function<bool(const std::shared_ptr<T>&, const std::shared_ptr<T>&)> comp) {
        comparator = comp;
        sort();
    }

    std::shared_ptr<T> getTop() const {
        return items.empty() ? nullptr : items.front();
    }

    std::vector<std::shared_ptr<T>> getTopN(int n) const {
        if (n <= 0 || items.empty()) return {};
        n = std::min(n, static_cast<int>(items.size()));
        return std::vector<std::shared_ptr<T>>(items.begin(), items.begin() + n);
    }

    size_t size() const { return items.size(); }
    bool empty() const { return items.empty(); }

    // Итераторы
    auto begin() { return items.begin(); }
    auto end() { return items.end(); }
    auto begin() const { return items.begin(); }
    auto end() const { return items.end(); }
};

// Основной класс чемпионата
class Championship {
private:
    std::string title;
    std::string season;
    std::string location;
    std::string startDate;
    std::string endDate;

    std::map<int, std::shared_ptr<Athlete>> athletes; // key: bibNumber
    std::vector<std::shared_ptr<Race>> races;

    // Рейтинги
    RankingList<Athlete> overallRanking;
    RankingList<Athlete> nationRanking;
    std::map<std::string, RankingList<Athlete>> disciplineRankings;

    // Статистика
    std::map<std::string, int> nationPoints; // Очки по странам

public:
    // Конструкторы
    Championship();
    Championship(const std::string& title, const std::string& season,
        const std::string& location, const std::string& startDate,
        const std::string& endDate);

    // Геттеры
    std::string getTitle() const;
    std::string getSeason() const;
    std::string getLocation() const;
    std::string getStartDate() const;
    std::string getEndDate() const;

    // Управление спортсменами
    void registerAthlete(std::shared_ptr<Athlete> athlete);
    void unregisterAthlete(int bibNumber);
    std::shared_ptr<Athlete> getAthleteByBibNumber(int bibNumber) const;
    std::shared_ptr<Athlete> getAthleteById(const std::string& id) const;
    std::vector<std::shared_ptr<Athlete>> getAthletesByCountry(const std::string& country) const;
    const std::map<int, std::shared_ptr<Athlete>>& getAllAthletes() const;

    // Управление гонками
    void addRace(std::shared_ptr<Race> race);
    void removeRace(const std::string& raceId);
    std::shared_ptr<Race> getRaceById(const std::string& raceId) const;
    std::vector<std::shared_ptr<Race>> getRacesByDiscipline(const std::string& discipline) const;
    const std::vector<std::shared_ptr<Race>>& getAllRaces() const;

    // Обновление статистики
    void updateOverallStandings();
    void updateNationStandings();
    void updateDisciplineStandings();

    // Поиск и фильтрация
    std::vector<std::shared_ptr<Athlete>> searchAthletes(const std::string& keyword) const;
    std::vector<std::shared_ptr<Race>> searchRaces(const std::string& keyword) const;

    // Статистика
    void printOverallStandings(int topN = 20) const;
    void printNationStandings() const;
    void printDisciplineStandings(const std::string& discipline) const;
    void printChampionshipInfo() const;

    // Рейтинги
    const RankingList<Athlete>& getOverallRanking() const;
    const RankingList<Athlete>& getNationRanking() const;
    const RankingList<Athlete>& getDisciplineRanking(const std::string& discipline) const;

    // Сериализация
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    // Шаблонная функция поиска
    template<typename Container, typename Predicate>
    static auto findIf(const Container& container, Predicate predicate) {
        return std::find_if(container.begin(), container.end(), predicate);
    }

    // Исключения
    class ChampionshipException : public std::runtime_error {
    public:
        ChampionshipException(const std::string& message) : std::runtime_error(message) {}
    };

    class DuplicateAthleteException : public ChampionshipException {
    public:
        DuplicateAthleteException(int bibNumber)
            : ChampionshipException("Athlete with bib number " + std::to_string(bibNumber) + " already exists") {
        }
    };

    class DuplicateRaceException : public ChampionshipException {
    public:
        DuplicateRaceException(const std::string& raceId)
            : ChampionshipException("Race with ID " + raceId + " already exists") {
        }
    };

    class NotFoundException : public ChampionshipException {
    public:
        NotFoundException(const std::string& what)
            : ChampionshipException(what + " not found") {
        }
    };
};

#endif // CHAMPIONSHIP_H