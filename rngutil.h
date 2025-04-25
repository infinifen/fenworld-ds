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

template <typename RNG>
class RngUtil {
    RNG rng;
public:
    RNG& getRng() {
        return rng;
    }

    explicit RngUtil(RNG rng)
        : rng(std::move(rng)) {
    }

    template <typename TI>
    TI randomFromVec(std::vector<TI>& vec) {
        auto idx = std::uniform_int_distribution<>(0, vec.size() - 1)(rng);
        return vec[idx];
    }

    bool roll(float chance) {
        return std::uniform_real_distribution<float>(0, 1)(rng) < chance;
    }
};

#endif //RNGUTIL_H
