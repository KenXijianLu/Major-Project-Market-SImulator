#include "TradingStrategy.h"

using namespace std;

// Store strategy's name and its buy/sell thresholds. 
TradingStrategy::TradingStrategy(const string& name,
                                 double buyThreshold,
                                 double sellThreshold)
    : name(name), buyThreshold(buyThreshold), sellThreshold(sellThreshold) {
}

double TradingStrategy::getBuyThreshold() const {
    return buyThreshold;
}

double TradingStrategy::getSellThreshold() const {
    return sellThreshold;
}