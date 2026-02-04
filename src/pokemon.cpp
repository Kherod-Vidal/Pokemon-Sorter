// filepath: c:\Users\khero\OneDrive\Documents\Pokemon Sorter\pokemon.cpp
#include "pokemon.h"
#include "json.hpp"
#include <fstream>
#include <iostream>

using namespace std;
using json = nlohmann::json;

vector<Pokemon> loadPokemons(const string& filename) {
    vector<Pokemon> pokes;
    ifstream loadFile(filename);
    if (!loadFile) {
        cerr << "Could not open " << filename << endl;
        return pokes;
    }
    json j;
    loadFile >> j;

    for (const auto& e : j) {
        Pokemon p;
        p.name = e.value("name", "");
        const auto& s = e["stats"];
        p.stats = { s.value("hp",0), s.value("attack",0), s.value("defense",0),
                    s.value("spAttack",0), s.value("spDefense",0), s.value("speed",0) };
        const auto& types = e["types"];
        // FIX: Check if types is an array to prevent type_error
        if (types.is_array()) {
            p.types[0] = types.size() > 0 ? typeFromString(types[0].get<string>()) : Type::None;
            p.types[1] = types.size() > 1 ? typeFromString(types[1].get<string>()) : Type::None;
        } else {
            p.types[0] = Type::None;
            p.types[1] = Type::None;
        }
        pokes.push_back(p);
    }

    return pokes;
}