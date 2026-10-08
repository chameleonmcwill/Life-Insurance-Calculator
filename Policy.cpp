//
// Created by mcwil on 10/6/2026.
//

#include "Policy.h"

Policy::Policy() {

}

// --- shared logic, overridable where a product differs ---
double Policy::netSinglePremium() const   // benefitAPV(holder age, term)
{
 return benefitAPV(holder.getAge(), term);
}

double Policy::annualPremium() const      // single premium / annuity factor
{
 if (premiumYears == 0)
 {
  return netSinglePremium();
 }
 // TODO: finish logic for this function
}

double Policy::reserve(int t) const       // prospective reserve at year t
{
 // TODO
}

std::string Policy::serialize() const     // one CSV line for saving
{
 // TODO
}

std::string Policy::describe() const      // text for the menu and reports
{
 // TODO
}

// getters
int Policy::getId() const {
  return id;
}

PolicyHolder Policy::getPolicyHolder() const {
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