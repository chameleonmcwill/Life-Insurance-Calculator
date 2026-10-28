//
// Created by mcwil on 10/6/2026.
//

#include "Portfolio.h"
#include "TermLife.h"
#include "Annuity.h"
#include "WholeLife.h"
#include "Sex.h"
#include <optional>
#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>
using namespace std;


Portfolio::Portfolio() {
    mortalityTable = new MortalityTable();
    currentId = 0;
}

void Portfolio::addPolicy(std::unique_ptr<Policy> policy) {
    policies.push_back(move(policy));
}

const Policy* Portfolio::getPolicy(int id) const {
    for (const auto& policy : policies) {
        if (policy->getId() == id) {
            return policy.get();    // raw pointer; the portfolio still owns it
        }
    }
    return nullptr;
}

bool Portfolio::removePolicy(int id) {
    for (int i = 0; i < policies.size(); i++)
    {
        if (policies[i]->getId() == id)
        {
            policies.erase(policies.begin() + i);
            return true;
        }
    }
    return false;
}

std::vector<std::unique_ptr<Policy>>& Portfolio::getPolicies() {
    return policies;
}

std::size_t Portfolio::size() const {
    return policies.size();
}

int Portfolio::getNextId() {
    currentId++;
    return currentId;
}

double Portfolio::totalSinglePremium() const {
    double total = 0;
    for (const auto & policy : policies)
    {
        total += policy->netSinglePremium();
    }
    return total;
}

double Portfolio::totalReserve(int t) const {
    double total = 0;
    for (const auto & policy : policies) {
        total += policy->reserve(t);
    }
    return total;
}

bool Portfolio::savePortfolio(const string& path) const {
    ofstream outputFile(path);

    if (!outputFile.is_open()) {
        return false;
    }

    outputFile << "type,id,name,age,sex,faceAmount,interestRate,term,premiumYears" << std::endl;
    for (const auto & policy : policies) {
        outputFile << policy -> serialize() << std::endl;
    }
    outputFile.close();
    return true;

}

std::unique_ptr<Policy> Portfolio::createPolicy(const string& line) const{
    std::stringstream ss(line);
    string type, id, name, age, sex, faceAmount, interestRate, term, premiumYears;

    getline(ss, type, ',');
    getline(ss, id, ',');
    getline(ss, name, ',');
    getline(ss, age, ',');
    getline(ss, sex, ',');
    getline(ss, faceAmount, ',');
    getline(ss, interestRate, ',');
    getline(ss, term, ',');
    getline(ss, premiumYears);          // last field: reads to the end of the line

    Sex s = Sex::Male;
    parseSex(sex, s);
    Policyholder holder(name, stoi(age), s);

    if (type == "TermLife")
    {
        return make_unique<TermLife>(stoi(id), holder, stod(faceAmount), stod(interestRate),
                                     stoi(term), stoi(premiumYears));
    }
    if (type == "WholeLife")
    {
        // stored term is ignored: WholeLife derives its own
        return make_unique<WholeLife>(stoi(id), holder, stod(faceAmount), stod(interestRate),
                                      stoi(premiumYears));
    }
    if (type == "Annuity")
    {
        // stored premiumYears (0) is ignored: annuities are single-premium
        return make_unique<Annuity>(stoi(id), holder, stod(faceAmount), stod(interestRate),
                                    stoi(term));
    }
    return nullptr;
}

// loadPortfolio rewritten to use it:
bool Portfolio::loadPortfolio(const string& path, string& errorMessage) {
    std::ifstream fileIn(path);
    if (!fileIn)
    {
        errorMessage = "Could not open file: " + path;
        return false;
    }

    string line;
    getline(fileIn, line);              // skip header

    while (getline(fileIn, line))
    {
        if (line.empty())
        {
            continue;
        }
        std::unique_ptr<Policy> policy = createPolicy(line);
        if (policy == nullptr)
        {
            errorMessage = "Unknown policy type in line: " + line;
            return false;
        }
        policies.push_back(std::move(policy));
    }
    return true;
}

bool Portfolio::exportReport(const string& path, int t) const {
    if (t < 0)
    {
        return false;
    }

    std::ofstream fileOut(path);
    if (!fileOut)
    {
        return false;
    }

    fileOut << std::fixed << std::setprecision(2);
    fileOut << "VALUATION REPORT\n";
    fileOut << "Valuation year: " << t << "\n";
    fileOut << "Number of policies: " << policies.size() << "\n";
    fileOut << "========================================\n\n";

    double totalSinglePremium = 0.0;
    double totalReserve = 0.0;

    for (const auto& policy : policies)
    {
        fileOut << policy->describe() << "\n";

        if (t > policy->getTerm())
        {
            // reserve(t) is only defined up to the end of the term
            fileOut << "  Reserve at year " << t << ": expired\n\n";
        }
        else
        {
            const double reserve = policy->reserve(t);
            fileOut << "  Reserve at year " << t << ": $" << reserve << "\n\n";
            totalReserve += reserve;
        }

        totalSinglePremium += policy->netSinglePremium();
    }

    fileOut << "========================================\n";
    fileOut << "Total single premiums (at issue): $" << totalSinglePremium << "\n";
    fileOut << "Total reserve at year " << t << ":       $" << totalReserve << "\n";

    fileOut.close();
    return !fileOut.fail();
}