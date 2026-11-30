#pragma once
#include <string>
#include <vector>
#include <stdexcept>
#include <utility>
#include <iomanip>
#include <sstream>
#include <QCoreApplication>
#include <QFile>

namespace tournament_detail {
    // Searches any vector using a caller-supplied condition.
    template <typename T, typename Predicate>
    bool containsIf(const std::vector<T>& items, Predicate predicate) {
        for (const T& item : items) {
            if (predicate(item)) {
                return true;
            }
        }
        return false;
    }
}

class Team {
private:
    std::string name = " ";
    int wins = 0, losses = 0;

public:
    Team(std::string newName, int newWins = 0, int newLosses = 0)
        : name(std::move(newName)), wins(newWins), losses(newLosses) {}

    std::string getName() const {
        return name;
    }

    int getWins() const {
        return wins;
    }

    int getLosses() const {
        return losses;
    }

    void tally(const std::string& result) {
        if (result == "WIN") {
            wins++;
        }
        else if (result == "LOSS") {
            losses++;
        }
    }
};

class Match {
private:
    Team team1, team2;
    int t1Score = 0, t2Score = 0;

public:
    Match(Team first, Team second) : team1(first), team2(second) {}

    Team getTeam(int team) {
        if (team == 1) {
            return team1;
        }
        else if (team == 2) {
            return team2;
        }
    }

    int getScore(int team) {
        if (team == 1) {
            return t1Score;
        }
        else if (team == 2) {
            return t2Score;
        }
    };

    // Returns the result of the match for the specified team (1 or 2) as a string: "WIN", "LOSS", or "DRAW".
    std::string getResult(int team) {
        int ourScore, theirScore;
        if (team == 1) {
            ourScore = t1Score;
            theirScore = t2Score;
        }
        else if (team == 2) {
            ourScore = t2Score;
            theirScore = t1Score;
        }

        if (ourScore > theirScore) {
            return "WIN";
        }
        else if (ourScore < theirScore) {
            return "LOSS";
        }
        else {
            return "DRAW";
        }
    }

    void addPoints(int team, int points) {
        if (team == 1) {
            t1Score += points;
        }
        else if (team == 2) {
            t2Score += points;
        }
    }
};

class TeamStore {
private:
    static std::vector<Team>& teams() {
        static std::vector<Team> savedTeams;
        return savedTeams;
    }

public:
    static QString filePath() {
        return QCoreApplication::applicationDirPath() + "/teams.txt";
    }

    static bool load() {
        QFile file(filePath());
        if (!file.exists()) {
            teams().clear();
            return true;
        }
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return false;
        }

        std::istringstream input(file.readAll().toStdString());
        std::vector<Team> loadedTeams;
        std::string line;
        while (std::getline(input, line)) {
            if (line.empty()) {
                continue;
            }
            std::istringstream record(line);
            std::string name;
            int wins = 0;
            int losses = 0;
            std::string extra;
            if (!(record >> std::quoted(name) >> wins >> losses) ||
                (record >> extra) || wins < 0 || losses < 0) {
                return false;
            }
            loadedTeams.emplace_back(name, wins, losses);
        }
        teams().swap(loadedTeams);
        return true;
    }

    static bool save() {
        std::ostringstream output;
        for (const Team& team : teams()) {
            output << std::quoted(team.getName()) << '\t'
                << team.getWins() << '\t' << team.getLosses() << '\n';
        }

        QFile file(filePath());
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
            return false;
        }
        const QByteArray contents = QByteArray::fromStdString(output.str());
        return file.write(contents) == contents.size() && file.flush();
    }

    static bool contains(const std::string& name) {
        return tournament_detail::containsIf(teams(), [&name](const Team& team) {
            return team.getName() == name;
        });
    }

    static bool addTeam(const std::string& name) {
        if (contains(name)) {
            return false;
        }
        teams().emplace_back(name);
        return true;
    }

    static bool removeTeam(const std::string& name) {
        for (auto it = teams().begin(); it != teams().end(); ++it) {
            if (it->getName() == name) {
                const auto index = it - teams().begin();
                const Team removedTeam = *it;
                teams().erase(it);
                if (save()) {
                    return true;
                }
                teams().insert(teams().begin() + index, removedTeam);
                return false;
            }
        }
        return false;
    }

    static const std::vector<Team>& getTeams() {
        return teams();
    }

    static bool recordMatch(Match match) {
        const std::string firstName = match.getTeam(1).getName();
        const std::string secondName = match.getTeam(2).getName();
        Team* first = nullptr;
        Team* second = nullptr;
        for (Team& team : teams()) {
            if (team.getName() == firstName) {
                first = &team;
            }
            if (team.getName() == secondName) {
                second = &team;
            }
        }
        if (first == nullptr || second == nullptr) {
            return false;
        }
        first->tally(match.getResult(1));
        second->tally(match.getResult(2));
        return save();
    }
};

class Tournament {
private:
    std::vector<Team> teams;

public:
    explicit Tournament(int totalTeams) {
        if (totalTeams != 4 && totalTeams != 8 && totalTeams != 16) {
            throw std::invalid_argument("Choose 4 or 8 teams for the tournament.");
        }
    }

    bool addTeam(const std::string& name)
    {
        if (name.empty() || tournament_detail::containsIf(teams, [&name](const Team& team) {
            return team.getName() == name;
        })) {
            return false;
        }

        teams.push_back(Team(name));
        return true;
    }

    void clearTeams()
    {
        teams.clear();
    }

    const std::vector<Team>& getTeams() const {
        return teams;
    }

    void removeTeam(const std::string& name) {
        for (auto it = teams.begin(); it != teams.end(); ++it) {
            if (it->getName() == name) {
                teams.erase(it);
                return;
            }
        }
    }
};