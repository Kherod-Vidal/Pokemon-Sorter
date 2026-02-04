// filepath: c:\Users\khero\OneDrive\Documents\Pokemon Sorter\pokemon.h
#pragma once

#include <string>
#include <array>
#include <vector>
#include "type.h"
#include "moveLoader.h"

enum StatIndex { HP = 0, Attack = 1, Defense = 2, SpAttack = 3, SpDefense = 4, Speed = 5, StatCount = 6 };

struct Pokemon {
    std::string name;
    std::array<int, StatCount> stats{};
    std::array<Type, 2> types{Type::None, Type::None};
    int points = 0;
    std::array<Move, 4> moves{};
};

std::vector<Pokemon> loadPokemons(const std::string& filename);