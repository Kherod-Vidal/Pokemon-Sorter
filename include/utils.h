#pragma once

#include <random>

// Random utilities
std::mt19937& globalRNG();
double randomMultiplier();
bool isCriticalHit(double critChancePercent);
int selectRandomPokemon(int maxExclusive);