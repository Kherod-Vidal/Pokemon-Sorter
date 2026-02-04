#include "moveLoader.h"
#include <fstream>
#include <iostream>

using json = nlohmann::json;
using namespace std;

void MoveLoader::loadMoveTable(const string& moveFile) {
    ifstream file(moveFile);
    if (!file.is_open()) {
        cerr << "Error opening file: " << moveFile << endl;
        return;
    }

    json data;
    file >> data;

    for (auto& entry : data["moves"]) {
        Move move;

        move.id   = entry["id"].get<int>();
        move.name = entry["name"].get<string>();
        move.key  = entry["key"].get<string>();

        string classStr = entry["class"].get<string>();
        if (classStr == "Physical") move.classType = MoveClass::Physical;
        else if (classStr == "Special") move.classType = MoveClass::Special;
        else move.classType = MoveClass::Status;

        move.moveType = typeFromString(entry["type"].get<string>());

        move.power    = entry["power"].is_null() ? 0 : entry["power"].get<int>();
        move.accuracy = entry["accuracy"].is_null() ? 100 : entry["accuracy"].get<int>();
        move.pp       = entry["pp"].get<int>();
        move.priority = entry["priority"].get<int>();
        move.critRate = entry["critRate"].get<int>();

        if (entry.contains("effects")) {
            for (auto& e : entry["effects"]) {
                MoveEffect effect;
                effect.type = e["type"].get<string>();
                if (e.contains("params"))
                    effect.params = e["params"];
                move.effects.push_back(effect);
            }
        }

        moveTable[move.id] = move;
    }
}

void MoveLoader::loadPokemonMoves(const string& pokemonFile) {
    ifstream file(pokemonFile);
    if (!file.is_open()) {
        cerr << "Error opening file: " << pokemonFile << endl;
        return;
    }

    json data;
    file >> data;

    for (auto& [pokemonName, movesetData] : data.items()) {
        PokemonMoveset moveset;

        for (auto& id : movesetData["levelUpMoves"])
            moveset.levelUpMoves.push_back(id);

        for (auto& id : movesetData["tmMoves"])
            moveset.tmMoves.push_back(id);

        for (auto& id : movesetData["eggMoves"])
            moveset.eggMoves.push_back(id);

        pokemonMoves[pokemonName] = moveset;
    }
}

void MoveLoader::printMoveTable() const {
    for (const auto& [id, move] : moveTable) {
        cout << id << ": " << move.name
             << " [" << typeToString(move.moveType) << "]"
             << " Power:" << move.power
             << " Acc:" << move.accuracy
             << " Pri:" << move.priority
             << endl;
    }
}

void MoveLoader::printPokemonMoves(const string& pokemonName) const {
    auto it = pokemonMoves.find(pokemonName);
    if (it == pokemonMoves.end()) {
        cout << pokemonName << " not found!\n";
        return;
    }

    const auto& set = it->second;

    cout << pokemonName << " Level-Up: ";
    for (int m : set.levelUpMoves) cout << m << " ";

    cout << "\nTM: ";
    for (int m : set.tmMoves) cout << m << " ";

    cout << "\nEgg: ";
    for (int m : set.eggMoves) cout << m << " ";

    cout << endl;
}
