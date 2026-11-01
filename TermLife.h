//
// Created by mcwil on 10/8/2026.
//

#ifndef M2OEP_TERMLIFE_H
#define M2OEP_TERMLIFE_H
#include "Policy.h"


class TermLife : public Policy
{
public:
    /**
     * Constructor for Term Life policy
     * @param id ID number of the policy
     * @param holder Policyholder object; owner of the policy
     * @param faceAmount Face amount of the policy
     * @param interestRate Interest rate in decimal for
     * @param term Term / Coverage length of the policy
     * @param premiumYears Number of years premiums will be paid
     */
    TermLife(int id, const Policyholder& holder, double faceAmount,
             double interestRate, int term, int premiumYears);

    double deathBenefit() const override;

    double expectedBenefit(int t) const override;

    /**
     * Benefit APV for Term life
     * @param age Age of the policyholder
     * @param remainingYears Remaining years of the term
     * @return Value of benefit APV
     */
    double benefitAPV(int age, int remainingYears) const override;

    /**
     * Returns a string of the type name
     * @return "TermLife"
     */
    std::string typeName() const override;

};


#endif // M2OEP_TERMLIFE_H
