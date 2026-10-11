//
// Created by mcwil on 10/8/2026.
//

#ifndef M2OEP_TERMLIFE_H
#define M2OEP_TERMLIFE_H
#include "Policy.h"


class TermLife : public Policy
{
public:

    double benefitAPV(int age, int remainingYears) const override;

    std::string typeName() const override;

};


#endif // M2OEP_TERMLIFE_H
