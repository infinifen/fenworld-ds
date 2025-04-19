//
// Created by fen on 18/04/25.
//

#ifndef RNGUTIL_H
#define RNGUTIL_H
#include <random>
#include <vector>

class RngUtil {
public:
    template <typename TI, typename RNG>
    static TI randomFromVec(std::vector<TI>& vec, RNG& rng) {
        auto idx = std::uniform_int_distribution<>(0, vec.size() - 1)(rng);
        return vec[idx];
    }

    template <typename RNG>
    static bool roll(float chance, RNG& rng) {
        return std::uniform_real_distribution<float>(0, 1)(rng) < chance;
    }
};

#endif //RNGUTIL_H
