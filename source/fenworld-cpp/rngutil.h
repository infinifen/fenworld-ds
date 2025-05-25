//
// Created by fen on 18/04/25.
//

#ifndef RNGUTIL_H
#define RNGUTIL_H
#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

#include "organism/OrganismFactory.h"

class RngUtil {
public:
    template <typename TI>
    TI randomFromVec(std::vector<TI>& vec) {
        int idx = rand() % vec.size();
        return vec[idx];
    }

    bool roll(float chance) {
        return (rand() % 1000) < (int) (chance * 1000);
    }
};

#endif //RNGUTIL_H
