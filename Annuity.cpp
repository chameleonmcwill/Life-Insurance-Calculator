//
// Created by mcwil on 10/8/2026.
//

#include "Annuity.h"
#include <cmath>

Annuity::Annuity(int id, const Policyholder& holder, double faceAmount,
                 double interestRate, int term)
    : Policy(id, holder, faceAmount, interestRate, term, 0) {}

double Annuity::benefitAPV(int age, int remainingYears) const {
    double benefit = 0;
    const double v = discount();
    const Sex s = holder.getSex();
    for (int k = 0; k < remainingYears; ++k) {
        benefit += std::pow(v, k) * mortalityTable->tpx(age, k, s);
    }
    return faceAmount * benefit;
}

std::string Annuity::typeName() const {
    return "Annuity";
}