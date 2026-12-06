#ifndef HAMMURABILAB_INCLUDE_SAVE_HPP_
#define HAMMURABILAB_INCLUDE_SAVE_HPP_

#include <random>

#include "Game.hpp"

bool SaveGame(const char* path,
    const GameState& state,
    const std::mt19937& generator);

bool LoadGame(const char* path,
    GameState& state,
    std::mt19937& generator);

bool DeleteSave(const char* path);

#endif  // HAMMURABILAB_INCLUDE_SAVE_HPP_