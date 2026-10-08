//
// Created by mcwil on 10/6/2026.
//

#ifndef M2OEP_POLICYHOLDER_H
#define M2OEP_POLICYHOLDER_H

#include <string>
#include "Sex.h"

class PolicyHolder
{

    public:
    /**
     * Default constructor
     * Populates with my personal information
     */
    PolicyHolder();

    /**
     * Constructor
     * @param n Name of the holder
     * @param a Age of the holder at issue
     * @param s Sex of the holder
     */
    PolicyHolder(std::string n, int a, Sex s);

    // getters

    /**
     * Getter for name
     * @return Name of the holder
     */
    std::string getName() const;

    /**
     * Getter for age
     * @return Age of the holder
     */
    int getAge() const;

    /**
     * Getter for sex
     * @return Sex of the holder
     */
    Sex getSex() const;

private:

    std::string name;
    int age;
    Sex sex;

};



#endif //M2OEP_POLICYHOLDER_H