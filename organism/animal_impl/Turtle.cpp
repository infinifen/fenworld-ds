//
// Created by fen on 19/04/25.
//

#include "Turtle.h"

#include "../../rngutil.h"

namespace fen::fenworld::organism {
    Turtle::Turtle(const XYCoords &position, int age, World &world) : Animal(1, 2, position, age, world) {
    }

    Turtle::Turtle(World &world): Animal(world) {
    }

    std::string Turtle::name() {
        return "Turtle";
    }

    std::string Turtle::getSpecies() const {
        return "Turtle";
    }

    char Turtle::drawCharacter() {
        return 'T';
    }

    Organism * Turtle::makeChild(XYCoords pos) {
        return new Turtle(pos, 0, world);
    }

    void Turtle::onCollide(Organism &attacker) {
        if (attacker.getStrength() < 5 && getSpecies() != attacker.getSpecies()) {
            world.organismLog(LogLevel::INFO, this, "Turtle reflects the attack.");
            attacker.revertPosition();
            return;
        }
        Animal::onCollide(attacker);
    }

    std::vector<XYCoords> Turtle::getPotentialMoves() {
        if (world.getRng().roll(MOVE_PROBABILITY)) {
            return Animal::getPotentialMoves();
        }
        world.organismLog(LogLevel::INFO, this, "Turtle not moving this round.");
        return std::vector<XYCoords>({{getX(), getY()}});
    }
}
