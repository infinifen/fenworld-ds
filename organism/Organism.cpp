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

    void Organism::action() {
        tickAge();
    }

    void Organism::onCollide(Organism &attacker) {
        if (this->strength > attacker.getStrength()) {
            world.kill(attacker);
        } else {
            world.kill(*this);
        }
    }

    int Organism::getInitiative() const {
        return this->initiative;
    }

    int Organism::getStrength() const {
        return this->strength;
    }

    int Organism::getX() const {
        return this->position.x();
    }

    int Organism::getY() const {
        return this->position.y();
    }

    void Organism::moveTo(XYCoords position) {
        this->returnPosition = position;
        this->position = position;
    }

    int Organism::compareByMoveOrder(const Organism *a, const Organism *b) {
        return a->getInitiative() < b->getInitiative() || (a->getInitiative() == b->getInitiative() && a->getAge() < b->getAge());
    }

    void Organism::revertPosition() {
        this->position = this->returnPosition;
    }

    Organism::Organism(int initiative, int strength, XYCoords position, int age, World &world) : initiative(initiative),
        strength(strength), position(position), returnPosition(position), age(age), world(world) {
        world.registerOrganism(this);
    }

    const XYCoords &Organism::getPosition() const {
        return position;
    }
}
