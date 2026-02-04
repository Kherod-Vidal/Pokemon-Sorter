// filepath: c:\Users\khero\OneDrive\Documents\Pokemon Sorter\utils.cpp
#include "utils.h"
#include "type.h"

using namespace std;

mt19937& globalRNG() {
    static random_device rd;
    static mt19937 gen(rd());
    return gen;
}

double randomMultiplier() {
    static uniform_real_distribution<> dist(0.85, 1.0);
    return dist(globalRNG());
}

bool isCriticalHit(double critChancePercent) {
    static uniform_real_distribution<> dist(0.0, 100.0);
    return dist(globalRNG()) < critChancePercent;
}

int selectRandomPokemon(int maxExclusive) {
    uniform_int_distribution<> dist(0, maxExclusive - 1);
    return dist(globalRNG());
}

