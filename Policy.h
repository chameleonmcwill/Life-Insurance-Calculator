//
// Created by mcwil on 10/6/2026.
//

#ifndef M2OEP_POLICY_H
#define M2OEP_POLICY_H


#include "PolicyHolder.h"
#include "MortalityTable.h"

class Policy
{
public:
    Policy();
    virtual ~Policy() = default;

    virtual double benefitAPV(int age, int remainingYears) const = 0;
    virtual std::string typeName() const = 0;

    // --- shared logic, overridable where a product differs ---
    virtual double netSinglePremium() const;   // benefitAPV(holder age, term)
    virtual double annualPremium() const;      // single premium / annuity factor
    virtual double reserve(int t) const;       // prospective reserve at year t
    virtual std::string serialize() const;     // one CSV line for saving
    virtual std::string describe() const;      // text for the menu and reports

    // getters
    int getId() const;
    PolicyHolder getPolicyHolder() const;
    double getFaceAmount() const;
    double getInterestRate() const;
    int getTerm() const;
    int getPremiumYears() const;

protected:
    double annuityDue(int age, int years) const;
    double discount() const;

private:

    int id;
    PolicyHolder holder;
    double faceAmount, interestRate;
    int term, premiumYears;
    const MortalityTable* mortalityTable;


};



#endif //M2OEP_POLICY_H