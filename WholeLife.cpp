//
// Created by mcwil on 10/8/2026.
//

#include "WholeLife.h"
#include <cmath>
#include <iostream>
#include <ostream>

static int remainingLifetime(const Policyholder& holder, const MortalityTable* table);

WholeLife::WholeLife(int id, const Policyholder& holder, double faceAmount,
                 double interestRate, int premiumYears)
: Policy(id, holder, faceAmount, interestRate,
         remainingLifetime(holder, &MortalityTable::instance()),
         premiumYears) {}

double WholeLife::deathBenefit() const {
    return faceAmount;
}

double WholeLife::expectedBenefit(int t) const {
    return faceAmount * mortalityTable -> tpx(holder.getAge(), t, holder.getSex()) * mortalityTable -> qx(holder.getAge() + t, holder.getSex());
}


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