//
// Created by fen on 22/04/25.
//

#include "OrganismFactory.h"

#include <optional>
#include <ranges>

namespace fen::fenworld::organism {
    bool OrganismFactory::isSpawnable(std::string &species) {
        return !unspawnableSpecies.contains(species);
    }

    void OrganismFactory::registerSpecies(const std::string &species,
                                          std::function<Organism *(World &)> &&uninitConstructor,
                                          std::function<Organism *(XYCoords, int, World &)> &&initConstructor,
                                          bool canBeSpawned) {
        speciesConstructors.insert_or_assign(std::string(species),
                                             std::pair(uninitConstructor, initConstructor));
        if (!canBeSpawned) {
            unspawnableSpecies.insert(species);
        }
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

    const std::vector<std::string> OrganismFactory::registeredSpecies() const {
        auto keys = std::views::keys(speciesConstructors);
        return std::vector<std::string>{keys.begin(), keys.end()};
    }

    const std::vector<std::string> OrganismFactory::registeredSpawnableSpecies() const {
        auto keys = std::views::keys(speciesConstructors) | std::views::filter([&](auto& a) {return !unspawnableSpecies.contains(a);});
        return std::vector<std::string>{keys.begin(), keys.end()};
    }
}
