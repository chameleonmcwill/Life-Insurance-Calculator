//
// Created by mcwil on 10/6/2026.
//

#include "PolicyHolder.h"

PolicyHolder::PolicyHolder() {
    name = "Camille McWilliams";
    age = 20;
    sex = Sex::Female;
}

PolicyHolder::PolicyHolder(std::string n, int a, Sex s) {
    name = std::move(n);
    age = a;
    sex = s;
}

// getters

std::string PolicyHolder::getName() const {
    return name;
}

int PolicyHolder::getAge() const {
    return age;
}

Sex PolicyHolder::getSex() const {
    return sex;
}

