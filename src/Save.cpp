#include "Save.hpp"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <string>

bool SaveGame(const char* path,
    const GameState& state,
    const std::mt19937& generator) {
    std::ofstream file(path);

    if (!file) {
        return false;
    }

    file << "CITY_STATE_V1\n";

    file << std::setprecision(17);

    file << state.year << ' '
        << state.population << ' '
        << state.grain << ' '
        << state.land << ' '
        << state.land_price << ' '
        << state.starvation_sum << '\n';

    file << state.previous.starved << ' '
        << state.previous.immigrants << ' '
        << state.previous.plague << ' '
        << state.previous.harvest_per_acre << ' '
        << state.previous.harvest << ' '
        << state.previous.rats << '\n';

    file << generator << '\n';

    file.close();

    return static_cast<bool>(file);
}

bool LoadGame(const char* path,
    GameState& state,
    std::mt19937& generator) {
    std::ifstream file(path);

    if (!file) {
        return false;
    }

    std::string version;
    GameState loaded;
    std::mt19937 loaded_generator;

    if (!(file >> version) || version != "CITY_STATE_V1") {
        return false;
    }

    if (!(file >> loaded.year
        >> loaded.population
        >> loaded.grain
        >> loaded.land
        >> loaded.land_price
        >> loaded.starvation_sum)) {
        return false;
    }

    if (!(file >> loaded.previous.starved
        >> loaded.previous.immigrants
        >> loaded.previous.plague
        >> loaded.previous.harvest_per_acre
        >> loaded.previous.harvest
        >> loaded.previous.rats)) {
        return false;
    }

    if (!(file >> loaded_generator)) {
        return false;
    }

    if (loaded.year < 1 || loaded.year > kTotalYears ||
        loaded.population <= 0 ||
        loaded.grain < 0 ||
        loaded.land < 0 ||
        loaded.land_price < 17 ||
        loaded.land_price > 26) {
        return false;
    }

    state = loaded;
    generator = loaded_generator;

    return true;
}

bool DeleteSave(const char* path) {
    return std::remove(path) == 0;
}