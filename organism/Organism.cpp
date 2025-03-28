//
// Created by fen on 25/03/25.
//

#include "Organism.h"

namespace fen::fenworld::organism {
    int Organism::getAge() const {
        return this->age;
    }

    void Organism::tickAge() {
        this->age++;
    }

    int Organism::getInitiative() const {
        return this->initiative;
    }

    int Organism::getStrength() const {
        return this->strength;
    }

    int Organism::getX() const {
        return this->position.x;
    }

    int Organism::getY() const {
        return this->position.y;
    }

    Organism::Organism(int initiative, int strength, XYCoords position, int age, World &world) : initiative(
            initiative), strength(strength), position(position), age(age), world(world) {
        world.registerOrganism(this);
    }

    const XYCoords &Organism::getPosition() const {
        return position;
    }
}