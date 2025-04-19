//
// Created by fen on 19/04/25.
//

#include "Plant.h"

#include <sstream>

#include "../rngutil.h"


namespace fen::fenworld::organism {
    void Plant::trySeed() {
        float roll = std::uniform_real_distribution<float>(0, 1)(world.rng);
        if (roll < seedProbability) {
            seed();
        }
    }

    void Plant::seed() {
        std::stringstream ss;
        ss << name() << " on " << getPosition() << " spreading";
        world.log(LogLevel::INFO, ss.str());
        auto newPlantSpace = getPossibleChildSpace();
        if (!newPlantSpace) {
            world.log(LogLevel::WARNING, "No possible seed space found, no plant will be spawned!");
            return;
        }
        ss.str("");
        ss << name() << " spawning plant at " << newPlantSpace.value();
        world.log(LogLevel::INFO, ss.str());

        makeChild(newPlantSpace.value());
    }

    void Plant::action() {
        trySeed();
        Organism::action();
    }

    void Plant::onCollide(Organism &attacker) {
        Organism::onCollide(attacker);
    }
}
