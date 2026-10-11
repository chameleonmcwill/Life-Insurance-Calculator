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

    explicit WholeLife(int id, const Policyholder& holder, double faceAmount,
                 double interestRate, int premiumYears,
                 const MortalityTable* table);
    double benefitAPV(int age, int remainingYears) const override;

    std::string typeName() const override;
};



#endif // M2OEP_WHOLELIFE_H
