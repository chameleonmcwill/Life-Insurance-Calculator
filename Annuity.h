//
// Created by mcwil on 10/8/2026.
//

#ifndef M2OEP_ANNUITY_H
#define M2OEP_ANNUITY_H
#include "Policy.h"

class Annuity : public Policy
{
public:
    /**
     * Constructor for annuity
     * @param id The policy id
     * @param holder The person who holds the policy
     * @param faceAmount Current amount in the policy
     * @param interestRate Interest rate
     * @param term Years of payments
     */
    Annuity(int id, const Policyholder& holder, double faceAmount,
                     double interestRate, int term);

    double deathBenefit() const override;

    double expectedBenefit(int t) const override;

    /**
     * Actuarial present value for annuity
     * The expected value of the present value of future payments
     * @param age The policyholder's age
     * @param remainingYears Remaining years of coverage
     * @return APV for this policy
     */
    double benefitAPV(int age, int remainingYears) const override;

    /**
     * Returns a string of the type of policy
     * @return "Annuity
     */
    std::string typeName() const override;

    /**
     * Gives a string with information about the policy
     * @return The policy type, ID, policyholder name and age, annual payment, interest rate, payment, and purchase price
     */
    std::string describe() const override;
};


#endif // M2OEP_ANNUITY_H
