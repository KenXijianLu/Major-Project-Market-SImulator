#include "SetupStorage.h"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <cctype>

using namespace std;

bool SimulatorSetup::isValid() const {
    const string whitespace = " \t\r\n\v\f";
    return !name.empty() && name.find_first_of(whitespace) == string::npos &&
           !ticker.empty() && ticker.find_first_of(whitespace) == string::npos &&
           isfinite(startingBalance) && startingBalance >= 0 &&
           isfinite(buyThreshold) && buyThreshold >= 0 &&
           isfinite(sellThreshold) && sellThreshold > buyThreshold;
}

SetupStorage::SetupStorage(const string& filename) : filename(filename) {
}

bool SetupStorage::save(const SimulatorSetup& setup) const {
    if (!setup.isValid()) {
        return false;
    }

    ofstream file(filename, ios::app);
    if (!file) {
        return false;
    }

    // Start on a new line even if an old record was cut off.
    file << '\n' << setprecision(numeric_limits<double>::max_digits10)
         << setup.name << ' ' << setup.ticker << ' ' << setup.startingBalance
         << ' ' << setup.buyThreshold << ' ' << setup.sellThreshold << '\n';

    file.close();
    return !file.fail();
}

map<string, SimulatorSetup> SetupStorage::readSetups() const {
    map<string, SimulatorSetup> setups;
    ifstream file(filename);
    string line;

    while (getline(file, line)) {
        istringstream input(line);
        SimulatorSetup setup;
        string extra;

        if ((input >> setup.name >> setup.ticker >> setup.startingBalance
                   >> setup.buyThreshold >> setup.sellThreshold) &&
            !(input >> extra) && setup.isValid()) {
            // A later valid record with the same name replaces the earlier one.
            setups[setup.name] = setup;
        }
    }

    if (file.bad()) {
        setups.clear();
    }

    return setups;
}

bool SetupStorage::load(const string& name, SimulatorSetup& setup) const {
    map<string, SimulatorSetup> setups = readSetups();
    auto found = setups.find(name);

    if (found == setups.end()) {
        return false;
    }

    setup = found->second;
    return true;
}

vector<string> SetupStorage::list() const {
    vector<string> names;

    for (const auto& entry : readSetups()) {
        names.push_back(entry.first);
    }

    return names;
}

// Convert a copy of the ticker to uppercase for comparison.
static string uppercaseTicker(string ticker) {
    for (char& letter : ticker) {
        letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    }
    return ticker;
}

vector<string> SetupStorage::listByTicker(const string& ticker) const {
    vector<string> names;
    string wantedTicker = uppercaseTicker(ticker);

    for (const auto& entry : readSetups()) {
        if (uppercaseTicker(entry.second.ticker) == wantedTicker) {
            names.push_back(entry.first);
        }
    }

    return names;
}