#include <iostream>
#include <vector>
#include <array>

#include "type.h"
#include "pokemon.h"
#include "fight.h"
#include "moveLoader.h"
#include "utils.h"

using namespace std;

int main() {
    array<array<double, NUM_TYPES>, NUM_TYPES> typeChart{};
    loadTypeChart(typeChart);

    auto pokemons = loadPokemons("pokemon_stats.json");

    cout << "Loaded " << pokemons.size() << " Pokémon.\n";

    if (pokemons.size() < 2) {
        cerr << "Not enough Pokémon loaded.\n";
        return 1;
    }

    constexpr int NUM_FIGHTS = 100;

    for (int i = 0; i < NUM_FIGHTS; i++) {
        int pok1Idx = selectRandomPokemon(pokemons.size());
        int pok2Idx = selectRandomPokemon(pokemons.size());

        pokemonFight(pokemons[pok1Idx], pokemons[pok2Idx], typeChart);

        if (i % 5000 == 0)
            cout << "Completed " << i << " fights\n";
    }

    displayEndPoints(pokemons);

    MoveLoader loader;
    loader.loadMoveTable("moves.json");
    loader.loadPokemonMoves("pokemon_moves_sv_compact.json");

    loader.printMoveTable();
    loader.printPokemonMoves("bulbasaur");

    cout << "Simulation complete.\n" << "Press Enter to exit.";
    cin.get();
    return 0;
}

