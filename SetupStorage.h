#ifndef SETUP_STORAGE_H
#define SETUP_STORAGE_H

#include <map>
#include <string>
#include <vector>

struct SimulatorSetup {
    std::string name;
    std::string ticker;
    double startingBalance = 0;
    double buyThreshold = 0;
    double sellThreshold = 0;

    bool isValid() const;
};

class SetupStorage {
private:
    std::string filename;

    std::map<std::string, SimulatorSetup> readSetups() const;

public:
    explicit SetupStorage(const std::string& filename);
    bool save(const SimulatorSetup& setup) const;
    bool load(const std::string& name, SimulatorSetup& setup) const;
    std::vector<std::string> list() const;
    std::vector<std::string> listByTicker(const std::string& ticker) const;
};

#endif