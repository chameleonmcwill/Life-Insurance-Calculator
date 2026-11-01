//
// Created by mcwil on 10/8/2026.
//

#include "Annuity.h"
#include <cmath>
#include <ios>
#include <iomanip>

Annuity::Annuity(int id, const Policyholder& holder, double faceAmount,
                 double interestRate, int term)
    : Policy(id, holder, faceAmount, interestRate, term, 0) {}

double Annuity::deathBenefit() const {
    return 0;
}

double Annuity::expectedBenefit(int t) const {
    return getFaceAmount() * mortalityTable -> tpx(holder.getAge(), t, holder.getSex());
}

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

std::string Annuity::describe() const {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2);

    out << "[" << typeName() << " #" << getId() << "] "
        << holder.getName() << " (age " << holder.getAge()
        << ", " << sexToString(holder.getSex()) << ")\n"
        << "  Annual payment: $" << faceAmount << "\n"
        << "  Interest rate:  " << (interestRate * 100.0) << "%\n"
        << "  Payment term:   " << term << " years\n"
        << "  Purchase price: $" << netSinglePremium();
    return out.str();
}