// filepath: c:\Users\khero\OneDrive\Documents\Pokemon Sorter\fight.h
#pragma once

#include <array>
#include "type.h"
#include "pokemon.h"

// Damage calculation
int calculateDamage(int level, int movePower, double attack, double defense,
                    double critChancePercent, double typeMultiplier, bool stab);
int damageCalculator(const Pokemon& attacker, const Pokemon& defender, Type moveType, int movePower,
                     const std::array<std::array<double, NUM_TYPES>, NUM_TYPES>& typeChart,
                     int level = 50, double critChancePercent = 6.0);

// Fight simulation
void pokemonFight(Pokemon& pok1, Pokemon& pok2, const std::array<std::array<double, NUM_TYPES>, NUM_TYPES>& typeChart);
void displayEndPoints(const std::vector<Pokemon>& pokemons);