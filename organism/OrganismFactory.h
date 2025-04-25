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

    public:
        OrganismFactory() = default;

        ~OrganismFactory() = default;

        void registerSpecies(const std::string &species, std::function<Organism *(World &)> &&uninitConstructor, std::function<Organism *(XYCoords,
                                 int, World &)> &&initConstructor);

        std::optional<Organism *> createUnitializedOrganism(const std::string& species, World &world) const;

        std::optional<Organism *> createOrganism(const std::string& species, XYCoords xy, int age, World &world) const;

        size_t speciesCount() const;

        decltype(std::views::keys(speciesConstructors)) registeredSpecies();

        const std::string& randomSpecies();
    };
}

#endif //ORGANISMFACTORY_H
