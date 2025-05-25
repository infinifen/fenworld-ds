//
// Created by fen on 28/03/25.
//

#include "Animal.h"

#include <sstream>

#include "../rngutil.h"

namespace fen::fenworld::organism {
    std::vector<XYCoords> Animal::getPotentialMoves() {
        return world.adjacentSquares({this->getX(), this->getY()});
    }

    void Animal::action(WorldAction action) {
        auto moves = getPotentialMoves();
        if (moves.empty()) {
            world.organismLog(LogLevel::WARNING, this, "No move candidates found, not making a move this turn");
            return;
        }
        auto newPosition = world.getRng().randomFromVec(moves);


        moveTo(newPosition);
        world.findAndResolveCollision(this);
        Organism::action(action);
    }

    Animal::Animal(World &world): Organism(world) {
    }

    Animal::Animal(int initiative, int strength, const XYCoords &position, int age, World &world): Organism(initiative, strength, position, age, world) {
    }

    void Animal::onCollide(Organism &attacker) {
        if (attacker.getSpecies() == getSpecies()) {
            attacker.revertPosition();
            if (attacker.getAge() < 1 || getAge() < 1) {
                world.organismLog(LogLevel::INFO, this, "Parent is too young; no child will be spawned");
                return;
            }

            std::optional<XYCoords> childPosition = getPossibleChildSpace();
            if (!childPosition.has_value()) {
                world.organismLog(LogLevel::WARNING, this, "No suitable place for child spawn; no child will be spawned!");
                return;
            }

            // std::stringstream ss;
            // ss << name() << " spawning child at " << childPosition.value();
            // world.organismLog(LogLevel::INFO, this, ss.str());

            makeChild(childPosition.value());
        } else {
            Organism::onCollide(attacker);
        }
    }
}
