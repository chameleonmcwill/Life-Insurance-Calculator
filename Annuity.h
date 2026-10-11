//
// Created by mcwil on 10/8/2026.
//

#ifndef M2OEP_ANNUITY_H
#define M2OEP_ANNUITY_H
#include "Policy.h"

class Annuity : public Policy
{
public:
    double benefitAPV(int age, int remainingYears) const;

    std::string typeName() const override;
};


#endif // M2OEP_ANNUITY_H
