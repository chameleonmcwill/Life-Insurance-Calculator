//
// Created by mcwil on 10/6/2026.
//

#ifndef M2OEP_POLICY_H
#define M2OEP_POLICY_H


#include "MortalityTable.h"
#include "Policyholder.h"

class Policy
{
public:
    /**
     * Constructor for policy
     * @param id ID of the policy
     * @param holder Person who has the policy
     * @param faceAmount Face dollar value of the policy
     * @param interestRate Policy interest rate
     * @param term Term/length of coverage
     * @param premiumYears Number of years premiums will be paid
     */
    Policy( int id, const Policyholder& holder, double faceAmount, double interestRate,
        int term, int premiumYears);

    /**
     * Default constructor for policy
     */
    Policy();

    /**
     * Default destructor
     */
    virtual ~Policy() = default;

    /**
     * Benefit actuarial present value
     * @param age Age of the policyholder
     * @param remainingYears Remaining coverage
     * @return Present value of expected future payments
     */
    virtual double benefitAPV(int age, int remainingYears) const = 0;

    // in Policy.h
    virtual double deathBenefit() const = 0;                 // what the policy pays on death

    virtual double expectedBenefit(int t) const = 0;         // expected payout in year t

    /**
     * Returns the type of policy
     * @return Overwritten for each policy type
     */
    virtual std::string typeName() const = 0;

    /**
     * Returns the benefit APV overwritten for each policy type
     * Total premiums you'll pay over the entire coverage
     * @return APV
     */
    virtual double netSinglePremium() const;   // benefitAPV(holder age, term)

    /**
     * Premium you'll pay per year
     * @return Total premium / annuity due
     */
    virtual double annualPremium() const;      // single premium / annuity factor

    /**
     * Expected value of future benefits - expected value of future net premiums
     * @param t Year of interest
     * @return Reserve at the given year
     */
    virtual double reserve(int t) const;       // prospective reserve at year t

    /**
     * Converts the policy information into one line for the CSV
    * @return A string containing typeName, id, policyholder age, name, sex, face amount, interest rate, term, and premium years
     */
    virtual std::string serialize() const;     // one CSV line for saving

    /**
     * Converts the policy information into readable text. Used to print information out to the menu and to the policy report.
     * @return A string of the policy's information customized for each policy type.
     */
    virtual std::string describe() const;      // text for the menu and reports

    bool projection(const std::string& path) const;

    // Getters
    int getId() const;
    Policyholder getPolicyHolder() const;
    double getFaceAmount() const;
    double getInterestRate() const;
    int getTerm() const;
    int getPremiumYears() const;

protected:


    /**
     *
     * @param age
     * @param years
     * @return
     */
    double annuityDue(int age, int years) const;

    /**
     *
     * @return
     */
    double discount() const;
    const MortalityTable* mortalityTable;
    int id;
    Policyholder holder;
    double faceAmount, interestRate;
    int term, premiumYears;
};



#endif //M2OEP_POLICY_H