#include "Stock.h"

using namespace std;

// Store the stock's ticker and it's list of prices.  
Stock::Stock(const string& ticker, const vector<double>& prices)
    : ticker(ticker), priceHistory(prices) {
}