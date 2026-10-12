//
// Created by mcwil on 10/6/2026.
//

#ifndef M2OEP_PORTFOLIO_H
#define M2OEP_PORTFOLIO_H

#include "MortalityTable.h"
#include "Policy.h"
#include <memory>
#include <optional>

class Portfolio
{
    public:
    Portfolio();
    void addPolicy(std::unique_ptr<Policy> policy);
    const Policy* getPolicy(int id) const;
    bool removePolicy(int id);
    std::vector<std::unique_ptr<Policy>>& getPolicies();
    std::size_t size() const;
    int getNextId();
    double totalSinglePremium() const;
    double totalReserve(int t) const;
    bool savePortfolio(const std::string& path) const;
    bool loadPortfolio(const std::string& path, std::string& errorMessage);
    std::unique_ptr<Policy> createPolicy(const std::string& line) const;
    bool exportReport(const std::string& path, int t) const;

private:
    MortalityTable* mortalityTable;
    std::vector<std::unique_ptr<Policy>> policies;
    int currentId;
};


#endif //M2OEP_PORTFOLIO_H