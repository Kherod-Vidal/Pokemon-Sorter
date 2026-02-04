#include "type.h"
#include "utils.h"

using namespace std;

Type typeFromString(const string& s) {
    static const unordered_map<string, Type> M = {
        {"Normal", Type::Normal}, {"Fire", Type::Fire}, {"Water", Type::Water},
        {"Electric", Type::Electric}, {"Grass", Type::Grass}, {"Ice", Type::Ice},
        {"Fighting", Type::Fighting}, {"Poison", Type::Poison}, {"Ground", Type::Ground},
        {"Flying", Type::Flying}, {"Psychic", Type::Psychic}, {"Bug", Type::Bug},
        {"Rock", Type::Rock}, {"Ghost", Type::Ghost}, {"Dragon", Type::Dragon},
        {"Dark", Type::Dark}, {"Steel", Type::Steel}, {"Fairy", Type::Fairy}
    };
    auto it = M.find(s);
    return (it != M.end()) ? it->second : Type::None;
}

string typeToString(Type t) {
    static const vector<string> names = {
        "Normal","Fire","Water","Electric","Grass","Ice","Fighting","Poison","Ground",
        "Flying","Psychic","Bug","Rock","Ghost","Dragon","Dark","Steel","Fairy"
    };
    if (t == Type::None) return "None";
    int idx = static_cast<int>(t);
    return (idx >= 0 && idx < NUM_TYPES) ? names[idx] : "Unknown";
}

double calculateTypeEffectiveness(
    const array<array<double, NUM_TYPES>, NUM_TYPES>& typeChart,
    Type moveType,
    const PokemonType& defender
) {
    int atk = static_cast<int>(moveType);
    int def1 = static_cast<int>(defender.primary);
    double mult1 = typeChart[atk][def1];
    double mult2 = (defender.secondary == Type::None)
        ? 1.0
        : typeChart[atk][static_cast<int>(defender.secondary)];
    return mult1 * mult2;
}

bool hasSTAB(Type moveType, const PokemonType& attacker) {
    return moveType == attacker.primary || moveType == attacker.secondary;
}

void loadTypeChart(array<array<double, NUM_TYPES>, NUM_TYPES>& typeChart) {
    for (auto& row : typeChart) row.fill(1.0);

    ifstream typeFile("PokemonTypeChart.txt");
    if (!typeFile) {
        cerr << "Error opening PokemonTypeChart.txt!\n";
        return;
    }

    string line;
    while (getline(typeFile, line)) {
        size_t colonPos = line.find(':');
        if (colonPos == string::npos) continue;

        string atkType = line.substr(0, colonPos);
        string rest = line.substr(colonPos + 1);

        auto trim = [](string& s) {
            s.erase(s.begin(), find_if(s.begin(), s.end(),
                [](unsigned char c){ return !isspace(c); }));
            s.erase(find_if(s.rbegin(), s.rend(),
                [](unsigned char c){ return !isspace(c); }).base(), s.end());
        };

        trim(atkType);

        stringstream ss(rest);
        string token;
        while (getline(ss, token, ',')) {
            trim(token);

            size_t eq = token.find('=');
            if (eq == string::npos) continue;

            string defType = token.substr(0, eq);
            double multiplier = stod(token.substr(eq + 1));

            Type atk = typeFromString(atkType);
            Type def = typeFromString(defType);

            if (atk != Type::None && def != Type::None) {
                typeChart[(int)atk][(int)def] = multiplier;
            }
        }
    }
}

Type randomMoveType() {
    uniform_int_distribution<> dist(0, NUM_TYPES - 1);
    return static_cast<Type>(dist(globalRNG()));
}