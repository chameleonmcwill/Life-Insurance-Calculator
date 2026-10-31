//
// Created by mcwil on 10/6/2026.
//

#ifndef M2OEP_CRMCWILL_MORTALITYTABLE_H
#define M2OEP_CRMCWILL_MORTALITYTABLE_H

#include <vector>
#include "Sex.h"
using std::vector;

class MortalityTable
{

    public:
        static constexpr double RADIX = 100000.0;

        //MortalityTable();
        static const MortalityTable& instance();

        /**
         *
         * @param age Current age
         * @param sex Sex of the person
         * @return Probability of a person of given age dying before reaching age + 1
         */
        double qx(int age, Sex sex) const;

        /**
         *
         * @param age Current age
         * @param sex Sex of the person
         * @return The likelihood of surviving the year
         */
        double px(int age, Sex sex) const;

        /**
         *
         * @param age Current age (x) of the person
         * @param t Number of years to survive in question
         * @param sex Sex of the person
         * @return The probability that a person aged exactly x will survive another t years
         */
        double tpx(int age, int t, Sex sex) const;

        /**
         *
         * @param age Age of cohort of interest
         * @param sex Sex of cohort of interest
         * @return The count of living individuals remaining from an original cohort of RADIX
         */
        double lx(int age, Sex sex) const;

        /**
         *
         * @return Maximum age in mortality table
         */
        int maxAge() const;


private:
    MortalityTable();
    vector <double> qx_male;
    vector <double> qx_female;
};




#endif //M2OEP_CRMCWILL_MORTALITYTABLE_H