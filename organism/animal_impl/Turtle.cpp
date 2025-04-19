//
// Created by fen on 19/04/25.
//

#include "Turtle.h"

namespace fen::fenworld::organism {
    Turtle::Turtle(const XYCoords &position, int age, World &world) : Animal(1, 2, position, age, world) {
    }

    std::string Turtle::name() {
        return "Turtle";
    }

    std::string Turtle::getSpecies() const {
        return "Turtle";
    }

    void Turtle::draw() {
    }

    Organism * Turtle::makeChild(XYCoords pos) {
        return new Turtle(pos, 0, world);
    }

    void Turtle::onCollide(Organism &attacker) {
        if (attacker.getStrength() < 5 && getSpecies() != attacker.getSpecies()) {
            world.log(LogLevel::INFO, "Turtle reflects the attack.");
            attacker.revertPosition();
            return;
        }
        Animal::onCollide(attacker);
    }

    std::vector<XYCoords> Turtle::getPotentialMoves() {
        float roll = std::uniform_real_distribution<float>(0, 1)(world.rng);
        if (roll < MOVE_PROBABILITY) {
            return Animal::getPotentialMoves();
        }
        world.log(LogLevel::INFO, "Turtle not moving this round.");
        return std::vector<XYCoords>({{getX(), getY()}});
    }
}
