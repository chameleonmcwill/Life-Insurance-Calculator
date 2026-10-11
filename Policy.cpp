//
// Created by mcwil on 10/6/2026.
//

#include "Policy.h"
#include <complex>
#include <iomanip>
using std::pow, std::max;

Policy::Policy() {

}

Policy::Policy(int id, const Policyholder& holder, double faceAmount, double interestRate,
        int term, int premiumYears) {
    this->id = id;
    this->holder = holder;
    this->faceAmount = faceAmount;
    this->interestRate = interestRate;
    this->term = term;
    this->premiumYears = premiumYears;
    mortalityTable = new MortalityTable();

}

// --- shared logic, overridable where a product differs ---
double Policy::netSinglePremium() const {
    return benefitAPV(holder.getAge(), term);
}

// single premium / annuity factor
double Policy::annualPremium() const {
    if (premiumYears == 0) {
        return netSinglePremium();
    }
    return netSinglePremium() / annuityDue(holder.getAge(), premiumYears);
}

// prospective reserve at year t
double Policy::reserve(const int t) const {
    const double future_benefits = benefitAPV(holder.getAge() +t, term - t);
    const int premium_remaining = max(premiumYears-t, 0);
    const double future_premiums = annualPremium() * annuityDue(holder.getAge() +t, premium_remaining);
    return future_benefits - future_premiums;
}

// one CSV line for saving
std::string Policy::serialize() const {
    std::ostringstream out;
    out << std::setprecision(10)
        << typeName() << ','
        << id << ','
        << holder.getName() << ','
        << holder.getAge() << ','
        << sexToString(holder.getSex()) << ','
        << faceAmount << ','
        << interestRate << ','
        << term << ','
        << premiumYears;
    return out.str();
}

// text for the menu and reports
std::string Policy::describe() const {
 // TODO
}

double Policy::annuityDue(const int age, const int years) const {
    if (years <= 0)
        return 0;
    int a = 0;
    const double v = discount();

    for (int k = 0; k < years; k++)
    {
        a += (pow(v, k))* k * mortalityTable->px(age, holder.getSex());
    }
    return a;
}

double Policy::discount() const {
    return 1 / (1 + interestRate);
}

// getters
int Policy::getId() const {
    return id;
}

Policyholder Policy::getPolicyHolder() const {
    return holder;
}


double Policy::getFaceAmount() const {
 return faceAmount;
}

double Policy::getInterestRate() const {
 return interestRate;
}

int Policy::getTerm() const {
 return term;
}

int Policy::getPremiumYears() const {
 return premiumYears;
}