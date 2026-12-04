#include "MarketSimulator.h"
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main() {
    double balance;
    string line;

    // Keep asking until the user enters a valid starting balance.
    while (true) {
        cout << "Enter your starting balance in dollars: ";
        if (!getline(cin, line)) {
            return 0;
        }
    
    // Read one number from the line and reject any extra text. Ex: "100abc"  
        istringstream input(line);
        char extra;

    // Only accept finite numbers that are zero or greater.
        if (input >> balance && !(input >> extra) &&
            isfinite(balance) && balance >= 0) {
            break;
        }

        cout << "Enter a number that is zero or greater.\n";
    }


    // Placeholders for now because my MarketSim constructor needs a stock and trading strategy. 
    Stock stock("DEMO", {100.0});
    TradingStrategy strategy("Demo", 95.0, 105.0);

    // Create the simulator and display the starting balance.
    MarketSimulator simulator(stock, strategy, balance);
    simulator.displayStartingBalance();

    return 0;
}