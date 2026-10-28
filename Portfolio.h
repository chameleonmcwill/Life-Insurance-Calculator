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
    /**
     * Portfolio constructor
     */
    Portfolio();

    /**
     * Used to add a new policy to the portfolio
     * @param policy The policy you want to add
     */
    void addPolicy(std::unique_ptr<Policy> policy);

    /**
     * Used to find a policy given the ID number
     * @param id The ID number of the policy
     * @return The policy with the corresponding ID number
     */
    const Policy* getPolicy(int id) const;

    /**
     * Removes a given policy from the portfolio
     * @param id The ID number of the policy to be removed
     * @return True if the policy was successfully removed and false otherwise
     */
    bool removePolicy(int id);

    /**
     * Gives a vector of all the policies in the portfolio.
     * @return A vector of pointers to all the policies in the portfolio
     */
    std::vector<std::unique_ptr<Policy>>& getPolicies();

    /**
     * Returns the size of the portfolio
     * @return Number of policies in the portfolio
     */
    std::size_t size() const;

    /**
     * Generates the next ID number for a policy
     * @return An integer of the next ID
     */
    int getNextId();

    /**
     * Returns the total premiums being paid for the entire portfolio
     * @return A double amount of the total premium to be paid
     */
    double totalSinglePremium() const;

    /**
     * The total reserve across all policies at year t
     * @param t The year of interest
     * @return Double amount of reserve for all policies at year t
     */
    double totalReserve(int t) const;

    /**
     * Writes a CSV style file of all the portfolio information.
     * @param path The file path the information will be written to
     * @return True if the portfolio is successfully saved, false otherwise
     */
    bool savePortfolio(const std::string& path) const;

    /**
     * Used to upload data about a portfolio from a csv
     * @param path The filepath the CSV is saved at
     * @param errorMessage Error message
     * @return True if the portfolio is successfully loaded
     */
    bool loadPortfolio(const std::string& path, std::string& errorMessage);

    /**
     * Creating a new policy for the portfolio from a CSV line
     * @param line The string line from the CSV
     * @return A pointer to the new policy created
     */
    std::unique_ptr<Policy> createPolicy(const std::string& line) const;

    /**
     * Writes a readable report at year t to the given file path
     * @param path File path the report will be saved to
     * @param t The year of interest
     * @return True if the report is successfully exported, false otherwise
     */
    bool exportReport(const std::string& path, int t) const;

private:
    /** Pointer to a mortality table to be used by the portfolio */
    MortalityTable* mortalityTable;
    /** A vector of pointers to all the policies in the portfolio */
    std::vector<std::unique_ptr<Policy>> policies;
    /** The current ID number the portfolio is on */
    int currentId;
};


#endif //M2OEP_PORTFOLIO_H