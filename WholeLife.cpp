//
// Created by mcwil on 10/8/2026.
//

#include "WholeLife.h"
#include <cmath>

static int remainingLifetime(const Policyholder& holder, const MortalityTable* table);

WholeLife::WholeLife(int id, const Policyholder& holder, double faceAmount,
                 double interestRate, int premiumYears, const MortalityTable* table)
: Policy(id, holder, faceAmount, interestRate,
         remainingLifetime(holder, table),
         premiumYears) {}


double WholeLife::benefitAPV(int age, int remainingYears) const {
    double benefit = 0;
    const double v = discount();
    const Sex s = holder.getSex();
    for (int k = 0; k < remainingYears; ++k )
    {
        benefit += std::pow(v, k+1) * mortalityTable->tpx(age, k,  s) * mortalityTable->qx(age + k, s);
    }

    return faceAmount * benefit;
}

std::string WholeLife::typeName() const {
    return "WholeLife";
}

static int remainingLifetime(const Policyholder& holder, const MortalityTable* table) {
    return table->maxAge() + 1 - holder.getAge();
}