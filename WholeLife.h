//
// Created by mcwil on 10/8/2026.
//

#ifndef M2OEP_WHOLELIFE_H
#define M2OEP_WHOLELIFE_H
#include "MortalityTable.h"
#include "Policy.h"


class WholeLife : public Policy
{
    public:
    /**
     *
     * @param id
     * @param holder
     * @param faceAmount
     * @param interestRate
     * @param premiumYears
     */
    explicit WholeLife(int id, const Policyholder& holder, double faceAmount,
                 double interestRate, int premiumYears);

    double deathBenefit() const override;

    double expectedBenefit(int t) const override;

    /**
     * Benefit APV for whole life
     * @param age Policyholder's age
     * @param remainingYears Years from the person's current age to the max age on the mortality table
     * @return The benefit APV as a double value
     */
    double benefitAPV(int age, int remainingYears) const override;

    /**
     * String of the policy type name
     * @return "WholeLife"
     */
    std::string typeName() const override;
};



#endif // M2OEP_WHOLELIFE_H
