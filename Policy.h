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
     *
     * @param id
     * @param holder
     * @param faceAmount
     * @param interestRate
     * @param term
     * @param premiumYears
     */
    Policy( int id, const Policyholder& holder, double faceAmount, double interestRate,
        int term, int premiumYears);
    /**
     *
     */
    Policy();
    /**
     *
     */
    virtual ~Policy() = default;

    /**
     *
     * @param age
     * @param remainingYears
     * @return
     */
    virtual double benefitAPV(int age, int remainingYears) const = 0;
    /**
     *
     * @return
     */
    virtual std::string typeName() const = 0;


    /**
     *
     * @return
     */
    virtual double netSinglePremium() const;   // benefitAPV(holder age, term)
    /**
     *
     * @return
     */
    virtual double annualPremium() const;      // single premium / annuity factor
    /**
     *
     * @param t
     * @return
     */
    virtual double reserve(int t) const;       // prospective reserve at year t
    /**
     *
     * @return
     */
    virtual std::string serialize() const;     // one CSV line for saving
    /**
     *
     * @return
     */
    virtual std::string describe() const;      // text for the menu and reports

    // Getters
    int getId() const;
    Policyholder getPolicyHolder() const;
    double getFaceAmount() const;
    double getInterestRate() const;
    int getTerm() const;
    int getPremiumYears() const;

protected:
    double annuityDue(int age, int years) const;
    double discount() const;
    const MortalityTable* mortalityTable;
    int id;
    Policyholder holder;
    double faceAmount, interestRate;
    int term, premiumYears;
};



#endif //M2OEP_POLICY_H