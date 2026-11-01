//
// Created by mcwil on 10/6/2026.
//

#include "Policy.h"
#include <complex>
#include <fstream>
#include <iomanip>
#include <algorithm>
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
    mortalityTable = &MortalityTable::instance();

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
    if (t < 0 || t > term) {
        throw std::invalid_argument("reserve: t must be between 0 and the term");
    }
    if (t == term)
    {
        return 0.0; // Coverage ends
    }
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
    std::ostringstream out;
    out << std::fixed << std::setprecision(2);

    out << "[" << typeName() << " #" << id << "] "
        << holder.getName() << " (age " << holder.getAge()
        << ", " << sexToString(holder.getSex()) << ")\n"
        << "  Face amount:    $" << faceAmount << "\n"
        << "  Interest rate:  " << (interestRate * 100.0) << "%\n"
        << "  Coverage term:  " << term << " years\n";

    if (premiumYears == 0)
    {
        out << "  Premium:        $" << netSinglePremium() << " (single payment)";
    }
    else
    {
        out << "  Premium years:  " << premiumYears << "\n"
            << "  Annual premium: $" << annualPremium();
    }
    return out.str();
}

bool Policy::projection(const std::string& path) const {
    std::ofstream outputFile(path);

    if (!outputFile.is_open()) {
        return false;
    }

    double cumul_premium = 0;
    outputFile << "policy_id,policy_type,scenario,interest_rate,year,age,survival_prob,premium_this_year,cumulative_premiums,death_benefit,value,expected_benefit,cumulative_payments_if_alive" << "\n";

    for (int t = 0; t <= term; t++)
    {
        outputFile << getId() << "," << typeName() << "," << "Base " << interestRate << ",";
        outputFile << interestRate << ",";
        outputFile << t << ",";
        outputFile << holder.getAge() + t<< ",";
        outputFile << mortalityTable -> tpx(holder.getAge(), t, holder.getSex()) << ",";
        if (premiumYears == 0 && t == 0)
        {
            outputFile << netSinglePremium() << ",";
            cumul_premium += netSinglePremium();
        }
        else if (t < premiumYears)
        {
            outputFile << annualPremium() << ",";
            cumul_premium += annualPremium();
        }
        else
            outputFile << "0,";
        outputFile << cumul_premium << ",";
        outputFile << deathBenefit() << ",";
        outputFile << expectedBenefit(t) << ",";
        outputFile << reserve(t) << ",";

        if (typeName() == "Annuity")
            outputFile << faceAmount * std::min(t + 1, term) << "\n";
        else
            outputFile << "NA" << "\n";
    }
    return true;

}

double Policy::annuityDue(const int age, const int years) const {
    if (years <= 0)
        return 0.0;

    double a = 0.0;
    const double v = discount();

    for (int k = 0; k < years; k++)
    {
        a += pow(v, k) *
             mortalityTable->tpx(age, k, holder.getSex());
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