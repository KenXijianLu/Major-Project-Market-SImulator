#include "Portfolio.h"

// Start w/ chosen amount of cash and zero shares. 
Portfolio::Portfolio(double startingBalance)
    : balance(startingBalance), sharesOwned(0) {
}

// Return the cash currently in the portfolio. 
double Portfolio::getBalance() const {
    return balance;
}