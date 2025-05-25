//
// Created by fen on 19/04/25.
//

#include "Plant.h"

#include <sstream>

#include "../rngutil.h"


namespace fen::fenworld::organism {

    Plant::Plant(World &world, float sp): Organism(world), seedProbability(sp) {
    }

    void Plant::trySeed() {
        if (world.getRng().roll(seedProbability)) {
            seed();
        }
    }

    void Plant::seed() {
        // std::stringstream ss;
        // ss << name() << " on " << getPosition() << " spreading";
        // world.organismLog(LogLevel::INFO, this, ss.str());
        auto newPlantSpace = getPossibleChildSpace();
        if (!newPlantSpace) {
            world.organismLog(LogLevel::WARNING, this, "No possible seed space found, no plant will be spawned!");
            return;
        }
        // ss.str("");
        // ss << name() << " spawning plant at " << newPlantSpace.value();
        // world.organismLog(LogLevel::INFO, this, ss.str());

        makeChild(newPlantSpace.value());
    }

    void Plant::action(WorldAction action) {
        trySeed();
        Organism::action(action);
    }

    void Plant::onCollide(Organism &attacker) {
        Organism::onCollide(attacker);
    }
}
