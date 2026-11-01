//
// Created by mcwil on 10/8/2026.
//

#include "TermLife.h"
#include <cmath>

TermLife::TermLife(int id, const Policyholder& holder, double faceAmount,
                   double interestRate, int term, int premiumYears)
    : Policy(id, holder, faceAmount, interestRate, term, premiumYears) {}

double TermLife::deathBenefit() const {
    return faceAmount;
}

double TermLife::expectedBenefit(int t) const {
    if (t >= term)
        return 0;
    return faceAmount * mortalityTable -> tpx(holder.getAge(), t, holder.getSex()) * mortalityTable -> qx(holder.getAge() + t, holder.getSex());
}

double TermLife::benefitAPV(int age, int remainingYears) const {
    double benefit = 0;
    const double v = discount();
    const Sex s = holder.getSex();
    for (int k = 0; k < remainingYears; ++k )
    {
        benefit += std::pow(v, k+1) * mortalityTable->tpx(age, k,  s) * mortalityTable->qx(age + k, s);
    }

    return faceAmount * benefit;

}

std::string TermLife::typeName() const{
    return "TermLife";
}