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
        return this->x;
    }

    int Organism::getY() const {
        return this->y;
    }

    Organism::Organism(int initiative, int strength, int x, int y, int age, World &world) : initiative(
            initiative), strength(strength), x(x), y(y), age(age), world(world) {}
}