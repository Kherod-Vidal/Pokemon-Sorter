#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include "type.h"
#include "json.hpp"

enum class MoveClass {
    Physical, Special, Status
};

enum class Target {
    single_foe, all_foes, single_ally, all_allies,
    user, random_foe, random_ally,
    adjacent_foes, adjacent_allies
};

enum class Weather {
    clear, rain, sun, sandstorm, hail, snowstorm
};

enum class LearnMethod {
    level_up, tm, egg
};

struct MoveEffect {
    std::string type;
    nlohmann::json params;
};

struct PokemonMoveset {
    std::vector<int> levelUpMoves;
    std::vector<int> tmMoves;
    std::vector<int> eggMoves;
};

struct Move {
    int id;
    std::string name;
    std::string key;

    MoveClass classType;
    Type moveType;

    int power;
    int accuracy;
    int pp;
    int priority;
    int critRate;

    Target target;

    std::vector<MoveEffect> effects;
    std::unordered_set<std::string> tags;
};

class MoveLoader {
public:
    std::unordered_map<int, Move> moveTable;
    std::unordered_map<std::string, PokemonMoveset> pokemonMoves;

    void loadMoveTable(const std::string& moveFile);
    void loadPokemonMoves(const std::string& pokemonFile);
    void printMoveTable() const;
    void printPokemonMoves(const std::string& pokemonName) const;
};
