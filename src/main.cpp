#include <iostream>
#include <random>

#include "Game.hpp"
#include "Save.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    constexpr char kSavePath[] = "save.txt";

    GameState state;

    std::mt19937 generator(std::random_device{}());

    std::cout << "=== Правитель города ===\n";
    std::cout << "Управляйте городом в течение десяти лет.\n";

    bool resumed = false;

    GameState saved_state;
    std::mt19937 saved_generator;

    if (LoadGame(kSavePath, saved_state, saved_generator)) {
        int choice;

        if (!ReadChoice(
            "Найдено сохранение. Продолжить (1) или начать заново (0): ",
            choice)) {
            return 0;
        }

        if (choice == 1) {
            state = saved_state;
            generator = saved_generator;
            resumed = true;
        }
    }

    if (!resumed) {
        state.land_price = RandomLandPrice(generator);
    }

    while (true) {
        PrintReport(state);

        if (!SaveGame(kSavePath, state, generator)) {
            std::cerr << "Не удалось сохранить прогресс.\n";
            return 1;
        }

        int choice;

        if (!ReadChoice("Начать год (1) или сохранить игру и выйти (0): ",
            choice) ||
            choice == 0) {
            std::cout << "Игра сохранена.\n";
            return 0;
        }

        Decision decision;

        if (!ReadDecision(state, decision)) {
            std::cout << "Прогресс сохранён на начало текущего года.\n";
            return 0;
        }

        RoundOutcome outcome =
            ApplyRound(state, decision, generator);

        if (outcome != RoundOutcome::kContinue) {
            PrintFinalResult(state, outcome);

            if (!DeleteSave(kSavePath)) {
                std::cerr << "Не удалось удалить старое сохранение.\n";
            }

            return 0;
        }

        ++state.year;
        state.land_price = RandomLandPrice(generator);
    }
}