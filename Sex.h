//
// Created by mcwil on 10/6/2026.
//

#ifndef M2OEP_CRMCWILL_SEX_H
#define M2OEP_CRMCWILL_SEX_H

#pragma once
#include <string>

enum class Sex { Male, Female };

// "M" or "F" - used when saving files and in reports.
std::string sexToString(Sex s);

// Accepts "M", "F", "male", "female" in any letter case.
// Returns true and sets out on success; returns false and leaves out unchanged otherwise.
bool parseSex(const std::string& text, Sex& out);

// 1 = Male, 2 = Female (matches the menu choices).
// Returns true and sets out on success; returns false and leaves out unchanged otherwise.
bool sexFromInt(int value, Sex& out);
 
#endif //M2OEP_CRMCWILL_SEX_H