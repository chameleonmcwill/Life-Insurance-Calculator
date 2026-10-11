//
// Created by mcwil on 10/11/2026.
//

// Sex.cpp
#include "Sex.h"

#include <algorithm>
#include <cctype>

std::string sexToString(Sex s) {
    return (s == Sex::Male) ? "M" : "F";
}

bool parseSex(const std::string& text, Sex& out) {
    std::string lower = text;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    if (lower == "m" || lower == "male") {
        out = Sex::Male;
        return true;
    }
    if (lower == "f" || lower == "female") {
        out = Sex::Female;
        return true;
    }
    return false;   // out left unchanged
}

bool sexFromInt(int value, Sex& out) {
    switch (value) {
    case 1: out = Sex::Male;   return true;
    case 2: out = Sex::Female; return true;
    default: return false;     // out left unchanged
    }
}