#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <unordered_map>
#include <vector>

// copypasted from https://stackoverflow.com/a/23119456
double
phi(double x)
{
  static const double RT2PI = sqrt(4.0*acos(0.0));

  static const double SPLIT = 7.07106781186547;

  static const double N0 = 220.206867912376;
  static const double N1 = 221.213596169931;
  static const double N2 = 112.079291497871;
  static const double N3 = 33.912866078383;
  static const double N4 = 6.37396220353165;
  static const double N5 = 0.700383064443688;
  static const double N6 = 3.52624965998911e-02;
  static const double M0 = 440.413735824752;
  static const double M1 = 793.826512519948;
  static const double M2 = 637.333633378831;
  static const double M3 = 296.564248779674;
  static const double M4 = 86.7807322029461;
  static const double M5 = 16.064177579207;
  static const double M6 = 1.75566716318264;
  static const double M7 = 8.83883476483184e-02;

  const double z = fabs(x);
  double c = 0.0;

  if(z<=37.0)
  {
    const double e = exp(-z*z/2.0);
    if(z<SPLIT)
    {
      const double n = (((((N6*z + N5)*z + N4)*z + N3)*z + N2)*z + N1)*z + N0;
      const double d = ((((((M7*z + M6)*z + M5)*z + M4)*z + M3)*z + M2)*z + M1)*z + M0;
      c = e*n/d;
    }
    else
    {
      const double f = z + 1.0/(z + 2.0/(z + 3.0/(z + 4.0/(z + 13.0/20.0))));
      c = e/(RT2PI*f);
    }
  }
  return x<=0.0 ? c : 1-c;
}
// copypaste end

enum Server : int {
    TENHOU,
    MAJSOUL,
};

using Room = int;

enum TenhouRoom : Room {
    NOVICE,
    LOWER_DAN,
    UPPER_DAN,
    PHOENIX,
};

enum MajsoulRoom : Room {
    BRONZE,
    SILVER,
    GOLD,
    JADE,
    // don't use throne for this project
};

struct Rank {
    Server server;
    Room room;
    std::string name;
    int startPt;
    int totalPt;
    std::vector<int> ptDelta;

    bool canDerank() const {
        if (server == Server::TENHOU) {
            if (startPt == 0) {
                return false;
            }
        }
        if (server == Server::MAJSOUL) {
            if (room == MajsoulRoom::BRONZE) {
                return false;
            }
            if (room == MajsoulRoom::SILVER && totalPt == 600) { // Adept 1
                return false;
            }
        }
        return true;
    }
};

std::vector<Rank> getTenhouRanks() {
    return {
        {Server::TENHOU, TenhouRoom::NOVICE, "Rookie", 0, 20, {30, 15, 0, 0}},
        {Server::TENHOU, TenhouRoom::NOVICE, "9 kyuu", 0, 20, {30, 15, 0, 0}},
        {Server::TENHOU, TenhouRoom::NOVICE, "8 kyuu", 0, 20, {30, 15, 0, 0}},
        {Server::TENHOU, TenhouRoom::NOVICE, "7 kyuu", 0, 20, {30, 15, 0, 0}},
        {Server::TENHOU, TenhouRoom::NOVICE, "6 kyuu", 0, 40, {30, 15, 0, 0}},
        {Server::TENHOU, TenhouRoom::NOVICE, "5 kyuu", 0, 60, {30, 15, 0, 0}},
        {Server::TENHOU, TenhouRoom::NOVICE, "4 kyuu", 0, 80, {30, 15, 0, 0}},
        {Server::TENHOU, TenhouRoom::NOVICE, "3 kyuu", 0, 100, {30, 15, 0, 0}},
        {Server::TENHOU, TenhouRoom::NOVICE, "2 kyuu", 0, 100, {30, 15, 0, -15}},

        {Server::TENHOU, TenhouRoom::LOWER_DAN, "1 kyuu", 0, 100, {60, 15, 0, -30}},
        {Server::TENHOU, TenhouRoom::LOWER_DAN, "1 dan", 200, 400, {60, 15, 0, -45}},
        {Server::TENHOU, TenhouRoom::LOWER_DAN, "2 dan", 400, 800, {60, 15, 0, -60}},
        {Server::TENHOU, TenhouRoom::LOWER_DAN, "3 dan", 600, 1200, {60, 15, 0, -75}},

        {Server::TENHOU, TenhouRoom::UPPER_DAN, "4 dan", 800, 1600, {75, 30, 0, -90}},
        {Server::TENHOU, TenhouRoom::UPPER_DAN, "5 dan", 1000, 2000, {75, 30, 0, -105}},
        {Server::TENHOU, TenhouRoom::UPPER_DAN, "6 dan", 1200, 2400, {75, 30, 0, -120}},

        {Server::TENHOU, TenhouRoom::PHOENIX, "7 dan", 1400, 2800, {90, 45, 0, -135}},
        {Server::TENHOU, TenhouRoom::PHOENIX, "8 dan", 1600, 3200, {90, 45, 0, -150}},
        {Server::TENHOU, TenhouRoom::PHOENIX, "9 dan", 1800, 3600, {90, 45, 0, -165}},
        {Server::TENHOU, TenhouRoom::PHOENIX, "10 dan", 2000, 4000, {90, 45, 0, -180}},

        {Server::TENHOU, TenhouRoom::PHOENIX, "Tenhou dan", 2000, 1000*1000*1000, {90, 45, 0, -180}},
    };
}

std::vector<Rank> getMajsoulRanks() {
    return {
        {Server::MAJSOUL, MajsoulRoom::BRONZE, "Novice 1", 0, 20, {15+20, 5+10, -5, -15}},
        {Server::MAJSOUL, MajsoulRoom::BRONZE, "Novice 2", 0, 80, {15+20, 5+10, -5, -15}},
        {Server::MAJSOUL, MajsoulRoom::BRONZE, "Novice 3", 0, 200, {15+20, 5+10, -5, -15}},

        {Server::MAJSOUL, MajsoulRoom::SILVER, "Adept 1", 300, 600, {15+40, 5+20, -5, -15-20}},
        {Server::MAJSOUL, MajsoulRoom::SILVER, "Adept 2", 400, 800, {15+40, 5+20, -5, -15-40}},
        {Server::MAJSOUL, MajsoulRoom::SILVER, "Adept 3", 500, 1000, {15+40, 5+20, -5, -15-60}},

        {Server::MAJSOUL, MajsoulRoom::GOLD, "Expert 1", 600, 1200, {15+80, 5+40, -5, -15-80}},
        {Server::MAJSOUL, MajsoulRoom::GOLD, "Expert 2", 700, 1400, {15+80, 5+40, -5, -15-100}},
        {Server::MAJSOUL, MajsoulRoom::GOLD, "Expert 3", 1000, 2000, {15+80, 5+40, -5, -15-120}},

        {Server::MAJSOUL, MajsoulRoom::JADE, "Master 1", 1400, 2800, {15+110, 5+55, -5, -15-165}},
        {Server::MAJSOUL, MajsoulRoom::JADE, "Master 2", 1600, 3200, {15+110, 5+55, -5, -15-180}},
        {Server::MAJSOUL, MajsoulRoom::JADE, "Master 3", 1800, 3600, {15+110, 5+55, -5, -15-195}},

        {Server::MAJSOUL, MajsoulRoom::JADE, "Saint 1", 2000, 4000, {15+110, 5+55, -5, -15-210}},
        {Server::MAJSOUL, MajsoulRoom::JADE, "Saint 2", 3000, 6000, {15+110, 5+55, -5, -15-225}},
        {Server::MAJSOUL, MajsoulRoom::JADE, "Saint 3", 4500, 9000, {15+110, 5+55, -5, -15-240}},

        {Server::MAJSOUL, MajsoulRoom::JADE, "Celestial", 4500, 1000*1000*1000, {15+110, 5+55, -5, -15-240}}, // as Saint 3, for simplicity
    };
}

const std::vector<Rank> TENHOU_RANKS = getTenhouRanks();
const std::vector<Rank> MAJSOUL_RANKS = getMajsoulRanks();
const std::vector<std::vector<Rank>> RANKS_BY_SERVER = {TENHOU_RANKS, MAJSOUL_RANKS};

struct Rating {
    double mu, sigma;
};

struct Player {
    int id;
    Rating rating;
    std::vector<int> rankId = {0, 0};
    std::vector<int> curPt = {0, 0};
    std::vector<int> gameCnt = {0, 0};
    std::vector<std::vector<int>> placesCnts = {{0, 0, 0, 0}, {0, 0, 0, 0}};

    void changePt(const Server server, const Room room, const int place) {
        const Rank& curRank = RANKS_BY_SERVER[server][rankId[server]];
        assert(curRank.room == room);
        curPt[server] += curRank.ptDelta[place];
        gameCnt[server]++;
        placesCnts[server][place]++;
        if (curPt[server] >= curRank.totalPt) {
            rankId[server]++;
            const Rank& nextRank = RANKS_BY_SERVER[server][rankId[server]];
            curPt[server] = nextRank.startPt;
        } else if (curPt[server] < 0) {
            if (curRank.canDerank()) {
                rankId[server]--;
                const Rank& prevRank = RANKS_BY_SERVER[server][rankId[server]];
                curPt[server] = prevRank.startPt;
            } else {
                curPt[server] = 0;
            }
        }
    }
};

const int NUM_PLAYERS = 3000;
const int NUM_ITERATIONS = 10000;

const double MIN_MU = 20;
const double MAX_MU = 30;
const double SIGMA = 5.0 / 3.0; // gives realistic probabilities
const double BETA = 25.0 / 6.0;

std::mt19937 RNG(322); 

// taken from openskill's plackett_luce.py
std::vector<double> getWinProbabilities(const std::vector<Rating>& r) {
    const int n = int(r.size());
    assert(n >= 2);

    if (n == 2) {
        const auto& a = r[0];
        const auto& b = r[1];
        double result = phi((a.mu - b.mu) / sqrt(2.0 * BETA * BETA + a.sigma * a.sigma + b.sigma * b.sigma));
        return {result, 1.0 - result};
    }

    std::vector<double> pp;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                continue;
            }
            const auto& a = r[i];
            const auto& b = r[j];
            double p = phi((a.mu - b.mu) / sqrt(2.0 * BETA * BETA + a.sigma * a.sigma + b.sigma * b.sigma));
            pp.push_back(p);
        }
    }

    std::vector<double> wp;
    for (int i = 0; i < n; i++) {
        double twp = 0.0;
        int start =  i * (n - 1);
        int end = (i + 1) * (n - 1);
        for (int j = start; j < end; j++) {
            twp += pp[j];
        }
        twp /= n - 1;
        wp.push_back(twp);
    }

    double tp = 0.0;
    for (const double p : wp) {
        tp += p;
    }
    for (int i = 0; i < n; i++) {
        wp[i] /= tp;
    }
    return wp;
}

// recursion
// - generate probabilities for 1st place
// - choose who takes 1st with weighted random
// - run recursively for 3 players, and so on
std::vector<int> generateRandomPlaces(const std::vector<Rating>& r) {
    const int n = int(r.size());
    if (n == 1) {
        return {0};
    }
    std::vector<int> places(n, -1);
    const std::vector<double> wp = getWinProbabilities(r);
    //std::cerr << "n = " << n << ", wp = "; for (auto x : wp) std::cerr << x << " "; std::cerr << std::endl;

    std::uniform_real_distribution<double> dist(0.0, 1.0);
    const double randVal = dist(RNG);
    int i = 0;
    double s = 0.0;
    while (true) {
        s += wp[i];
        if (s >= randVal || i == n - 1) { // in case of floating point errors
            break;
        }
        i++;
    }
    //std::cerr << "random: " << randVal << " " << i << std::endl;
    places[i] = 0;

    std::vector<Rating> nextR;
    for (int j = 0; j < n; j++) {
        if (j != i) {
            nextR.push_back(r[j]);
        }
    }
    const std::vector<int> nextPlaces = generateRandomPlaces(nextR);
    for (int j = 0, nextIndex = 0; j < n; j++) {
        if (j != i) {
            places[j] = nextPlaces[nextIndex++] + 1;
        }
    }
    //std::cerr << "places: "; for (auto x : places) std::cerr << x << " "; std::cerr << std::endl;
    return places;
}

void emulateTable(const Server server, const Room room, std::vector<int> table, std::vector<Player>& players) {
    assert(table.size() == 4);

    std::vector<Rating> ratings;
    for (int i = 0; i < 4; i++) {
        const int playerId = table[i];
        ratings.push_back(players[playerId].rating);
    }
    const std::vector<int> places = generateRandomPlaces(ratings);

    for (int i = 0; i < 4; i++) {
        const int place = places[i];
        const int playerId = table[i];
        Player& player = players[playerId];
        player.changePt(server, room, place);
    }
}

void printPlayers(std::vector<Player> players) {
    for (int serverId = 0; serverId < 2; serverId++) {
        std::cout << "Ranking on server " << serverId << std::endl;
        std::sort(players.begin(), players.end(), [&serverId](const auto& a, const auto& b) {
            if (a.rankId[serverId] != b.rankId[serverId]) {
                return a.rankId[serverId] > b.rankId[serverId];
            }
            if (a.curPt[serverId] != b.curPt[serverId]) {
                return a.curPt[serverId] > b.curPt[serverId];
            }
            return a.id < b.id;
        });
        for (const Player& player : players) {
            const int rankId = player.rankId[serverId];
            const Rank& rank = RANKS_BY_SERVER[serverId][rankId];
            std::cout << "  Player " << player.id << "/" << NUM_PLAYERS << "(" << player.rating.mu << "): ";
            std::cout << "[" << rank.name << " (" << player.curPt[serverId] << "/" << rank.totalPt << "), " << player.gameCnt[serverId] << "g, ";
            for (int place = 0; place < 4; place++) {
                if (place > 0) std::cout << '-';
                std::cout << player.placesCnts[serverId][place];
            }
            std::cout << "] ";
            for (int otherServerId = 0; otherServerId < 2; otherServerId++) {
                if (otherServerId == serverId) {
                    continue;
                }
                const int otherRankId = player.rankId[otherServerId];
                const Rank& otherRank = RANKS_BY_SERVER[otherServerId][otherRankId];
                std::cout << "[" << otherRank.name << " (" << player.curPt[otherServerId] << "/" << otherRank.totalPt << "), " << player.gameCnt[otherServerId] << "g, ";
                for (int place = 0; place < 4; place++) {
                    if (place > 0) std::cout << '-';
                    std::cout << player.placesCnts[otherServerId][place];
                }
                std::cout << "] ";
            }
            std::cout << std::endl;
        }
    }
}

void debugRatings() {
    std::vector<Rating> r = {
        Rating{27, SIGMA},
        Rating{27, SIGMA},
        Rating{27, SIGMA},
        Rating{29, SIGMA},
    };

    auto wp = getWinProbabilities(r);
    for (auto x : wp) std::cerr << x << " ";
    std::cerr << std::endl;

    std::vector<std::vector<int>> counts(4, std::vector<int>(4));
    for (int i = 0; i < 1000000; i++) {
        auto rp = generateRandomPlaces(r);
        for (int id = 0; id < 4; id++) {
            counts[id][rp[id]]++;
        }
    }
    for (int id = 0; id < 4; id++) {
        std::cerr << "places for player with r = " << r[id].mu << ": ";
        for (auto x : counts[id]) std::cerr << x << " ";
        std::cerr << std::endl;
    }
}

int main() {
    RNG.seed(322);
    std::cout.setf(std::ios::fixed);
    std::cerr.setf(std::ios::fixed);
    std::cout.precision(3);
    std::cerr.precision(3);

    for (const std::vector<Rank>& ranks : RANKS_BY_SERVER) {
        for (const Rank& rank : ranks) {
            if (rank.startPt > 0 && rank.totalPt < 1000 * 1000 * 1000) {
                assert(rank.startPt * 2 == rank.totalPt);
            }
        }
    }

    //debugRatings(); exit(0);
    
    std::normal_distribution<double> norm((MIN_MU + MAX_MU) / 2.0, SIGMA);
    std::vector<double> mus;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        //mu.push_back(MIN_MU + i * (MAX_MU - MIN_MU) / (NUM_PLAYERS - 1));
        mus.push_back(norm(RNG));
    }
    std::sort(mus.begin(), mus.end());
    std::cerr << "Rating percentiles: " << mus[0] << ' ' << mus[NUM_PLAYERS / 4] << ' ' << mus[NUM_PLAYERS / 2] << ' ' << mus[3 * NUM_PLAYERS / 4] << ' ' << mus.back() << std::endl;
    
    std::vector<Player> players;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        Rating rating{mus[i], SIGMA};
        players.push_back({i, rating});
    }

    for (int iteration = 1; iteration <= NUM_ITERATIONS; iteration++) {
        std::map<std::pair<Server, Room>, std::vector<int>> pools;
        for (const Player& player : players) {
            for (int serverId = 0; serverId < 2; serverId++) {
                const int rankId = player.rankId[serverId];
                const Rank& rank = RANKS_BY_SERVER[serverId][rankId];
                pools[{rank.server, rank.room}].push_back(player.id);
            }
        }

        for (auto& [key, pool] : pools) {
            const auto& [server, room] = key;
            std::shuffle(pool.begin(), pool.end(), RNG);
            for (int i = 3; i < int(pool.size()); i += 4) {
                std::vector<int> table = {pool[i - 3], pool[i - 2], pool[i - 1], pool[i]};
                emulateTable(server, room, table, players);
            }
        }

        if (iteration % std::max(1, NUM_ITERATIONS / 100) == 0) {
            std::cerr << "Ended iteration " << iteration << " / " << NUM_ITERATIONS << std::endl;
        }
    }

    printPlayers(players);

    std::cerr << "FINISHED" << std::endl;
}
