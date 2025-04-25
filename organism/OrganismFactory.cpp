//
// Created by fen on 22/04/25.
//

#include "OrganismFactory.h"

#include <optional>

namespace fen::fenworld::organism {
    void OrganismFactory::registerSpecies(const std::string &species,
                                          std::function<Organism *(World &)> &&uninitConstructor,
                                          std::function<Organism *(XYCoords, int, World &)> &&initConstructor) {
        speciesConstructors.insert_or_assign(std::string(species),
                                             std::pair(uninitConstructor, initConstructor));
    }

    std::optional<Organism *> OrganismFactory::createUnitializedOrganism(const std::string& species, World &world) const {
        auto lambda_location = speciesConstructors.find(species);
        if (lambda_location == speciesConstructors.end()) {
            return std::nullopt;
        }
        return lambda_location->second.first(world);
    }

    std::optional<Organism *> OrganismFactory::createOrganism(const std::string& species, XYCoords xy, int age, World &world) const {
        auto lambda_location = speciesConstructors.find(species);
        if (lambda_location == speciesConstructors.end()) {
            return std::nullopt;
        }
        return lambda_location->second.second(xy, age, world);
    }

    size_t OrganismFactory::speciesCount() const {
        return speciesConstructors.size();
    }

    decltype(std::views::keys(OrganismFactory::speciesConstructors))  OrganismFactory::registeredSpecies() {
        return std::views::keys(speciesConstructors);
    }
}
