//
// Created by mcwil on 10/6/2026.
//

#include "MortalityTable.h"
#include <iostream>
#include <fstream>
#include <iomanip>

bool loadMortalityTable(vector<double>& vmale, vector<double>& vfemale);

MortalityTable::MortalityTable() {
    if (!loadMortalityTable(qx_male, qx_female) || qx_male.size() != qx_female.size() || qx_male.size() == 0)
    {
        throw std::runtime_error("MortalityTable load failed");
    }
}

const MortalityTable& MortalityTable::instance() {
    static MortalityTable table;
    return table;
}

double MortalityTable::qx(int age, Sex sex) const {
    if (age < 0) {
        throw std::out_of_range("qx: negative age");
    }
    if (age > maxAge()) {
        return 1.0;
    }
    if (sex == Sex::Male)
    {
        return qx_male[age];
    }
    return qx_female[age];
}

double MortalityTable::px(int age, Sex sex) const {
    double qx;
    if (sex == Sex::Male)
        qx = qx_male[age];
    else
        qx = qx_female[age];
    return (1 - qx);
}

// survive t years from age
double MortalityTable::tpx(int age, int t, Sex sex) const {
    double result = 1.0;                 // 0px = 1
    for (int k = 0; k < t; ++k) {
        result *= px(age + k, sex);
    }
    return result;
}
// optional, for reports
double MortalityTable::lx(int age, Sex sex) const {
    return RADIX * tpx(0, age, sex);
}

int MortalityTable::maxAge() const {
    return qx_male.size() - 1;
}



bool loadMortalityTable(vector<double>& vmale, vector<double>& vfemale) {

    std::ifstream fileIn;
    fileIn.open("mortality_table.csv");
    if (fileIn)
    {
        std::string header, newline, male, female, line;
        // Grabbing the header
        getline(fileIn, header);

        while (fileIn)
        {
            getline(fileIn, line);
            std::stringstream ss(line);
            getline(ss, male, ',');
            getline(ss, female, ',');

            if (fileIn)
            {
                vmale.push_back(std::stod(male));
                vfemale.push_back(std::stod(female));
            }
        }
    } else
    {
        return false;
    }
    fileIn.close();
    return true;
}