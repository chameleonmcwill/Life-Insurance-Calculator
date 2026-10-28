//
// Created by mcwil on 10/6/2026.
//

#include "Policyholder.h"

Policyholder::Policyholder() {
    name = "Camille McWilliams";
    age = 20;
    sex = Sex::Female;
}

Policyholder::Policyholder(std::string n, int a, Sex s) {
    name = std::move(n);
    age = a;
    sex = s;
}

// getters

std::string Policyholder::getName() const {
    return name;
}

int Policyholder::getAge() const {
    return age;
}

Sex Policyholder::getSex() const {
    return sex;
}

