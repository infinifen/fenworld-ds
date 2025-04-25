//
// Created by fen on 22/04/25.
//

#ifndef ORGANISMFACTORY_H
#define ORGANISMFACTORY_H
#include <functional>
#include <optional>
#include <string>
#include <unordered_map>
#include <ranges>
#include <set>

#include "../XYCoords.h"

namespace fen::fenworld {
    class World;
}

namespace fen::fenworld::organism {
    class Organism;

    class OrganismFactory {
        std::unordered_map<std::string,
            std::pair<std::function<Organism*(World &)>,
                std::function<Organism*(XYCoords, int, World &)> > > speciesConstructors;
        std::set<std::string> unspawnableSpecies;
        bool isSpawnable(std::string &species);

    public:
        OrganismFactory() = default;

        ~OrganismFactory() = default;

        void registerSpecies(const std::string &species, std::function<Organism *(World &)> &&uninitConstructor,
                             std::function<Organism *(XYCoords,
                                                      int, World &)> &&initConstructor, bool canBeSpawned);

        std::optional<Organism *> createUnitializedOrganism(const std::string &species, World &world) const;

        std::optional<Organism *> createOrganism(const std::string &species, XYCoords xy, int age, World &world) const;

        size_t speciesCount() const;

        const std::vector<std::string> registeredSpecies() const;

        const std::vector<std::string> registeredSpawnableSpecies() const;
    };
}

#endif //ORGANISMFACTORY_H
