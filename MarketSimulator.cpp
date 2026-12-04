#include "MarketSimulator.h"
#include <iomanip>
#include <iostream>

using namespace std;

// Set up the simulator and give the portfolio the user's starting balance. 
MarketSimulator::MarketSimulator(const Stock& stock,
                                 const TradingStrategy& strategy,
                                 double startingBalance)
    : stock(stock),
      strategy(strategy),
      portfolio(startingBalance),
      startingBalance(startingBalance),
      daysSimulated(0) {
}

// Gets the cash balance from the portofolio and show it with two decimal places
void MarketSimulator::displayStartingBalance() const {
    cout << "Starting balance: $" << fixed << setprecision(2)
         << portfolio.getBalance() << '\n';
}