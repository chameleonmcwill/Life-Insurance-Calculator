//
// Created by mcwil on 10/8/2026.
//

#ifndef M2OEP_TERMLIFE_H
#define M2OEP_TERMLIFE_H
#include "Policy.h"


class TermLife : public Policy
{
public:
    TermLife(int id, const Policyholder& holder, double faceAmount,
             double interestRate, int term, int premiumYears);

    double benefitAPV(int age, int remainingYears) const override;

    std::string typeName() const override;

};


#endif // M2OEP_TERMLIFE_H
