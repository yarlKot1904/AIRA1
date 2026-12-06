#include "Game.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

    constexpr int kFoodPerPerson = 20;
    constexpr int kLandPerPerson = 10;
    constexpr double kSeedPerAcre = 0.5;

    int RandomInt(std::mt19937& generator,
        int min,
        int max) {
        std::uniform_int_distribution<int> distribution(min, max);

        return distribution(generator);
    }

    bool ReadInt(const char* prompt, int& value) {
        while (true) {
            std::cout << prompt;

            std::string line;
            if (!std::getline(std::cin, line)) {
                return false;
            }

            std::istringstream input(line);
            char extra;

            if ((input >> value) && !(input >> extra)) {
                return true;
            }

            std::cout << "Введите целое число.\n";
        }
    }

}  // namespace

int RandomLandPrice(std::mt19937& generator) {
    return RandomInt(generator, 17, 26);
}

bool ReadChoice(const char* prompt, int& choice) {
    while (ReadInt(prompt, choice)) {
        if (choice == 0 || choice == 1) {
            return true;
        }

        std::cout << "Введите 0 или 1.\n";
    }

    return false;
}


const char* ValidateDecision(const GameState& state,
    const Decision& decision) {
    if (decision.buy_land < 0 ||
        decision.sell_land < 0 ||
        decision.food < 0 ||
        decision.sow_land < 0) {
        return "Значения не могут быть отрицательными.";
    }

    double purchase_cost =
        static_cast<double>(decision.buy_land) * state.land_price;

    if (purchase_cost > state.grain) {
        return "Недостаточно пшеницы для покупки земли.";
    }

    int available_land = state.land + decision.buy_land;

    if (decision.sell_land > available_land) {
        return "Недостаточно земли для продажи.";
    }

    available_land -= decision.sell_land;

    double available_grain =
        state.grain - purchase_cost +
        static_cast<double>(decision.sell_land) * state.land_price;

    if (decision.food > available_grain) {
        return "Недостаточно пшеницы для питания жителей.";
    }

    if (decision.sow_land > available_land) {
        return "Недостаточно земли для посева.";
    }

    if (decision.sow_land > state.population * kLandPerPerson) {
        return "Недостаточно жителей для обработки такого количества земли.";
    }

    double seed_cost = decision.sow_land * kSeedPerAcre;

    if (seed_cost > available_grain - decision.food) {
        return "Недостаточно пшеницы для посева.";
    }

    return nullptr;
}

bool ReadDecision(const GameState& state,
    Decision& decision) {
    while (true) {
        Decision candidate;

        if (!ReadInt("Сколько акров земли купить? ", candidate.buy_land) ||
            !ReadInt("Сколько акров земли продать? ", candidate.sell_land) ||
            !ReadInt("Сколько бушелей пшеницы выделить на еду? ", candidate.food) ||
            !ReadInt("Сколько акров земли засеять? ", candidate.sow_land)) {
            return false;
        }

        const char* error = ValidateDecision(state, candidate);

        if (error == nullptr) {
            decision = candidate;
            return true;
        }

        std::cout << error << "\nВведите решения заново.\n";
    }
}

RoundOutcome ApplyRound(GameState& state,
    const Decision& decision,
    std::mt19937& generator) {
    RoundReport report;

    state.land += decision.buy_land - decision.sell_land;

    state.grain -=
        static_cast<double>(decision.buy_land) * state.land_price;

    state.grain +=
        static_cast<double>(decision.sell_land) * state.land_price;

    state.grain -= decision.food;
    state.grain -= decision.sow_land * kSeedPerAcre;

    report.harvest_per_acre = RandomInt(generator, 1, 6);
    report.harvest =
        decision.sow_land * report.harvest_per_acre;

    state.grain += report.harvest;

    int max_rats = static_cast<int>(state.grain * 0.07);

    report.rats = RandomInt(generator, 0, max_rats);
    state.grain -= report.rats;

    int old_population = state.population;
    int fed_people = decision.food / kFoodPerPerson;

    if (fed_people < old_population) {
        report.starved = old_population - fed_people;
    }

    double starvation_percent =
        100.0 * report.starved / old_population;

    state.starvation_sum += starvation_percent;
    state.population -= report.starved;

    state.previous = report;

    if (starvation_percent > 45.0 || state.population == 0) {
        return RoundOutcome::kLost;
    }

    double immigrants =
        report.starved / 2.0 +
        (5 - report.harvest_per_acre) * state.grain / 600.0 +
        1.0;

    if (immigrants < 0) {
        immigrants = 0;
    }

    if (immigrants > 50) {
        immigrants = 50;
    }

    report.immigrants = static_cast<int>(immigrants);
    state.population += report.immigrants;

    report.plague = RandomInt(generator, 1, 100) <= 15;

    if (report.plague) {
        state.population /= 2;
    }

    state.previous = report;

    if (state.population == 0) {
        return RoundOutcome::kLost;
    }

    if (state.year == kTotalYears) {
        return RoundOutcome::kCompleted;
    }

    return RoundOutcome::kContinue;
}

void PrintReport(const GameState& state) {
    std::cout << "\n==============================\n";
    std::cout << "Год " << state.year
        << " из " << kTotalYears << '\n';
    std::cout << "==============================\n";

    if (state.year > 1) {
        if (state.previous.starved > 0) {
            std::cout << "Умерло от голода: "
                << state.previous.starved << '\n';
        }

        if (state.previous.immigrants > 0) {
            std::cout << "Прибыло жителей: "
                << state.previous.immigrants << '\n';
        }

        std::cout << "Чума: "
            << (state.previous.plague ? "да" : "нет")
            << '\n';

        std::cout << "Собрано пшеницы: "
            << state.previous.harvest << " бушелей\n";

        std::cout << "Урожайность (бушелей с акра): "
            << state.previous.harvest_per_acre << '\n';

        std::cout << "Пшеницы съедено крысами: "
            << state.previous.rats << '\n';
    }

    std::cout << "Население: " << state.population << '\n';
    std::cout << "Пшеница: " << state.grain << " бушелей\n";
    std::cout << "Земля: " << state.land << " акров\n";
    std::cout << "Цена одного акра (бушелей): " << state.land_price << '\n';
}

void PrintFinalResult(const GameState& state,
    RoundOutcome outcome) {
    std::cout << "\n=== Итоги правления ===\n";

    std::cout << "Население: " << state.population << '\n';
    std::cout << "Пшеница: " << state.grain << '\n';
    std::cout << "Земля: " << state.land << '\n';
    std::cout << "Умерло от голода за последний год: "
        << state.previous.starved << '\n';

    if (outcome == RoundOutcome::kLost) {
        std::cout << "Правление завершилось поражением.\n";
        return;
    }

    double p = state.starvation_sum / kTotalYears;
    double l = static_cast<double>(state.land) / state.population;

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Среднегодовая смертность от голода: " << p << "%\n";
    std::cout << "Акров на одного жителя: " << l << '\n';

    if (p > 33 && l < 7) {
        std::cout << "Оценка: плохо\n";
    }
    else if (p > 10 && l < 9) {
        std::cout << "Оценка: удовлетворительно\n";
    }
    else if (p > 3 && l < 10) {
        std::cout << "Оценка: хорошо\n";
    }
    else {
        std::cout << "Оценка: отлично\n";
    }
}