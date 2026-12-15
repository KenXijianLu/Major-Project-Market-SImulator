#include "MarketSimulator.h"
#include "SetupStorage.h"
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

bool readWord(const string& prompt, string& word) {
    string line;

    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return false;
        }

        istringstream input(line);
        string extra;
        if ((input >> word) && !(input >> extra)) {
            return true;
        }

        cout << "Enter one word.\n";
    }
}

bool readAmount(const string& prompt, double& amount) {
    string line;

    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return false;
        }

        istringstream input(line);
        string extra;
        if ((input >> amount) && !(input >> extra) &&
            isfinite(amount) && amount >= 0) {
            return true;
        }

        cout << "Enter a number that is zero or greater.\n";
    }
}

bool readNewSetup(SimulatorSetup& setup) {
    if (!readWord("Setup name (one word): ", setup.name) ||
        !readWord("Stock ticker: ", setup.ticker) ||
        !readAmount("Enter your starting balance in dollars: ", setup.startingBalance) ||
        !readAmount("Buy threshold: ", setup.buyThreshold)) {
        return false;
    }

    while (readAmount("Sell threshold: ", setup.sellThreshold)) {
        if (setup.sellThreshold > setup.buyThreshold) {
            return true;
        }

        cout << "The sell threshold must be higher than the buy threshold.\n";
    }

    return false;
}

void showSetup(const SimulatorSetup& setup) {
    // Rebuild the simulator from the chosen settings with sample price data.
    Stock stock(setup.ticker, {100.0});
    TradingStrategy strategy(setup.name, setup.buyThreshold, setup.sellThreshold);
    MarketSimulator simulator(stock, strategy, setup.startingBalance);

    cout << "\nSetup: " << setup.name << '\n';
    simulator.displaySetup();
}

int main() {
    SetupStorage storage("setups.txt");

    while (true) {
        cout << "\n1. Create a setup\n"
             << "2. Load a setup\n"
             << "3. List saved setups\n"
             << "4. Search by ticker\n"
             << "5. Quit\n"
             << "Choice: ";

        string choice;
        if (!getline(cin, choice) || choice == "5") {
            break;
        }

        if (choice == "1") {
            SimulatorSetup setup;
            if (!readNewSetup(setup)) {
                break;
            }

            showSetup(setup);
            cout << "Save this setup? (y/n): ";

            string answer;
            if (!getline(cin, answer)) {
                break;
            }

            if (answer == "y" || answer == "Y") {
                if (storage.save(setup)) {
                    cout << "Saved " << setup.name << ".\n";
                } else {
                    cout << "Could not save the setup.\n";
                }
            }
        } else if (choice == "2") {
            string name;
            if (!readWord("Setup name to load: ", name)) {
                break;
            }

            SimulatorSetup setup;
            if (storage.load(name, setup)) {
                showSetup(setup);
            } else {
                cout << "No readable setup named " << name << ".\n";
            }
        } else if (choice == "3") {
            vector<string> names = storage.list();
            if (names.empty()) {
                cout << "No readable saved setups.\n";
            } else {
                cout << "Saved setups:\n";
                for (const string& name : names) {
                    cout << "- " << name << '\n';
                }
            }
                } else if (choice == "4") {
            string ticker;
            if (!readWord("Stock ticker to search for: ", ticker)) {
                break;
            }

            vector<string> names = storage.listByTicker(ticker);
            if (names.empty()) {
                cout << "No saved setups for " << ticker << ".\n";
            } else {
                cout << "Saved setups for " << ticker << ":\n";
                for (const string& name : names) {
                    cout << "- " << name << '\n';
                }
            }
        } else {
            cout << "Choose 1, 2, 3, 4, or 5.\n";
        }
    }

    return 0;
}