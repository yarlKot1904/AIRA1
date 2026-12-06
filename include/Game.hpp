#ifndef HAMMURABILAB_INCLUDE_GAME_HPP_
#define HAMMURABILAB_INCLUDE_GAME_HPP_

#include <random>

inline constexpr int kTotalYears = 10;

struct RoundReport {
    int starved = 0;
    int immigrants = 0;
    bool plague = false;

    int harvest_per_acre = 0;
    int harvest = 0;
    int rats = 0;
};

struct GameState {
    int year = 1;
    int population = 100;
    double grain = 2800.0;
    int land = 1000;
    int land_price = 0;

    double starvation_sum = 0.0;

    RoundReport previous;
};

struct Decision {
    int buy_land = 0;
    int sell_land = 0;
    int food = 0;
    int sow_land = 0;
};

enum class RoundOutcome {
    kContinue,
    kCompleted,
    kLost
};

int RandomLandPrice(std::mt19937& generator);

bool ReadChoice(const char* prompt, int& choice);

bool ReadDecision(const GameState& state, Decision& decision);

RoundOutcome ApplyRound(GameState& state,
    const Decision& decision,
    std::mt19937& generator);

void PrintReport(const GameState& state);

void PrintFinalResult(const GameState& state,
    RoundOutcome outcome);

#endif  // HAMMURABILAB_INCLUDE_GAME_HPP_