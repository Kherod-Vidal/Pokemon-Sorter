// filepath: c:\Users\khero\OneDrive\Documents\Pokemon Sorter\fight.cpp
#include "fight.h"
#include "utils.h"
#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

int calculateDamage(int level, int movePower, double attack, double defense,
                    double critChancePercent, double typeMultiplier, bool stab) {
    const double base = (((2.0 * level / 5.0) + 2.0) * movePower * (attack / defense)) / 50.0 + 2.0;
    const double stabMult = stab ? 1.5 : 1.0;
    const double critMult = isCriticalHit(critChancePercent) ? 2.0 : 1.0;
    const double randMult = randomMultiplier();
    return static_cast<int>(round(base * stabMult * critMult * typeMultiplier * randMult));
}

int damageCalculator(const Pokemon& attacker, const Pokemon& defender, Type moveType, int movePower,
                     const array<array<double, NUM_TYPES>, NUM_TYPES>& typeChart,
                     int level, double critChancePercent) {
    PokemonType atkType{ attacker.types[0], attacker.types[1] };
    PokemonType defType{ defender.types[0], defender.types[1] };

    bool stab = hasSTAB(moveType, atkType);
    double typeMultiplier = calculateTypeEffectiveness(typeChart, moveType, defType);
    double attackStat = static_cast<double>(attacker.stats[Attack]);
    double defenseStat = static_cast<double>(defender.stats[Defense]);

    return calculateDamage(level, movePower, attackStat, defenseStat, critChancePercent, typeMultiplier, stab);
}

void pokemonFight(Pokemon& pok1, Pokemon& pok2, const array<array<double, NUM_TYPES>, NUM_TYPES>& typeChart) {
    int pok1HP = pok1.stats[HP];
    int pok2HP = pok2.stats[HP];

    cout << pok1.name << " vs " << pok2.name << "!" << endl;

    int turn = 0;
    int localWinner = -1;
    int globalWinner = -1;
    bool continueBattle = true;

    enum class TurnOrder { First, Second };
    TurnOrder order = (pok1.stats[Speed] > pok2.stats[Speed]) ? TurnOrder::First :
                      (pok2.stats[Speed] > pok1.stats[Speed]) ? TurnOrder::Second :
                      (selectRandomPokemon(2) == 0) ? TurnOrder::First : TurnOrder::Second;

    while (pok1HP > 0 && pok2HP > 0 && continueBattle && turn < 30) {
        if (order == TurnOrder::First) {
            Type moveType = randomMoveType();
            int damage = damageCalculator(pok1, pok2, moveType, 50, typeChart);
            pok2HP -= damage;
            cout << pok1.name << " deals " << damage << " damage to " << pok2.name
                 << " (HP left: " << max(pok2HP, 0) << ")" << endl;
            if (pok2HP <= 0) {
                localWinner = 0;
                continueBattle = false;
            } else {
                moveType = randomMoveType();
                damage = damageCalculator(pok2, pok1, moveType, 50, typeChart);
                pok1HP -= damage;
                cout << pok2.name << " deals " << damage << " damage to " << pok1.name
                     << " (HP left: " << max(pok1HP, 0) << ")" << endl;
                if (pok1HP <= 0) {
                    localWinner = 1;
                    continueBattle = false;
                }
            }
        } else {
            // Similar logic for Second first
            Type moveType = randomMoveType();
            int damage = damageCalculator(pok2, pok1, moveType, 50, typeChart);
            pok1HP -= damage;
            cout << pok2.name << " deals " << damage << " damage to " << pok1.name
                 << " (HP left: " << max(pok1HP, 0) << ")" << endl;
            if (pok1HP <= 0) {
                localWinner = 1;
                continueBattle = false;
            } else {
                moveType = randomMoveType();
                damage = damageCalculator(pok1, pok2, moveType, 50, typeChart);
                pok2HP -= damage;
                cout << pok1.name << " deals " << damage << " damage to " << pok2.name
                     << " (HP left: " << max(pok2HP, 0) << ")" << endl;
                if (pok2HP <= 0) {
                    localWinner = 0;
                    continueBattle = false;
                }
            }
        }
        turn++;
    }

    if (!continueBattle) {
        if (order == TurnOrder::First) {
            globalWinner = localWinner;
        } else {
            globalWinner = 1 - localWinner;
        }
    } else {
        globalWinner = -1;
    }

    if (globalWinner == 0) {
        cout << pok1.name << " wins!" << endl;
        pok1.points += 3;
    } else if (globalWinner == 1) {
        cout << pok2.name << " wins!" << endl;
        pok2.points += 3;
    } else {
        cout << "It's a draw!" << endl;
        pok1.points += 1;
        pok2.points += 1;
    }
}

void displayEndPoints(const vector<Pokemon>& pokemons) {
    vector<pair<string, int>> pointsList;
    for (const auto& p : pokemons) {
        pointsList.emplace_back(p.name, p.points);
    }
    sort(pointsList.begin(), pointsList.end(),
         [](const pair<string, int>& a, const pair<string, int>& b) {
             return b.second < a.second;
         });

    cout << "Final Points:" << endl;
    for (const auto& entry : pointsList) {
        cout << entry.first << ": " << entry.second << " points" << endl;
    }
}