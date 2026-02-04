#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <array>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <sstream>
#include <cctype>
#include "json.hpp"

enum class Type : int {
    None = -1,
    Normal, Fire, Water, Electric, Grass, Ice,
    Fighting, Poison, Ground, Flying, Psychic, Bug,
    Rock, Ghost, Dragon, Dark, Steel, Fairy,
    Count
};

constexpr int NUM_TYPES = static_cast<int>(Type::Count);

struct PokemonType {
    Type primary = Type::None;
    Type secondary = Type::None;
};

// Function declarations (implementations moved to typeLogic.cpp)
Type typeFromString(const std::string& s);
std::string typeToString(Type t);
double calculateTypeEffectiveness(
    const std::array<std::array<double, NUM_TYPES>, NUM_TYPES>& typeChart,
    Type moveType,
    const PokemonType& defender
);
bool hasSTAB(Type moveType, const PokemonType& attacker);
void loadTypeChart(std::array<std::array<double, NUM_TYPES>, NUM_TYPES>& typeChart);
Type randomMoveType();