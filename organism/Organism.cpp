//
// Created by fen on 25/03/25.
//

#include "Organism.h"

#include <sstream>

#include "../rngutil.h"

namespace fen::fenworld::organism {
    int Organism::getAge() const {
        return this->age;
    }

    void Organism::tickAge() {
        this->age++;
    }

    void Organism::action(WorldAction action) {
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

    void Organism::increaseStrength(int amount) {
        strength += amount;
    }

    int Organism::getX() const {
        return this->position.x();
    }

    int Organism::getY() const {
        return this->position.y();
    }

    void Organism::moveTo(XYCoords position) {
        // std::stringstream ss;
        // ss << name() << " moving: " << getPosition() << " -> " << position;
        // world.organismLog(LogLevel::INFO, this, ss.str());

        this->returnPosition = this->position;
        this->position = position;
    }

    int Organism::compareByMoveOrder(const Organism *a, const Organism *b) {
        return a->getInitiative() > b->getInitiative() || (
                   a->getInitiative() == b->getInitiative() && a->getAge() > b->getAge());
    }

    std::optional<XYCoords> Organism::getPossibleChildSpace() {
        auto pos = world.adjacentSquares({getX(), getY()});
        std::erase_if(pos, [&](auto &xy) {
            return world.findAt(xy).has_value();
        });
        if (pos.empty()) {
            return std::nullopt;
        }
        return world.getRng().randomFromVec(pos);
    }


    bool Organism::isValid() const {
        return valid;
    }

    void Organism::revertPosition() {
        this->position = this->returnPosition;
    }

    Organism::Organism(World &world): initiative(0), strength(0), position(0, 0), returnPosition(0, 0), age(0),
                                      world(world), valid(false) {
    }

    Organism::Organism(int initiative, int strength, XYCoords position, int age, World &world) : initiative(initiative),
        strength(strength), position(position), returnPosition(position), age(age), world(world), valid(true) {
        world.registerOrganism(this);
    }

    const XYCoords &Organism::getPosition() const {
        return position;
    }

    Organism *Organism::makeChild(XYCoords pos) {
        auto org = world.getFact().createOrganism(getSpecies(), pos, 0, world);
        if (!org) {
            // throw std::runtime_error("makeChild tried to create unregistered organism species");
        }
        return *org;
    }

    void Organism::serialize(std::ostream &os) {
        os << initiative << " " << strength << " " << age << " " << position.x() << " " << position.y() << " ";
        os << returnPosition.x() << " " << returnPosition.y() << std::endl;
    }

    void Organism::deserialize(std::istream &is) {
        int x, y, rx, ry;
        is >> initiative >> strength >> age >> x >> y >> rx >> ry;
        position = {x, y};
        returnPosition = {rx, ry};
        valid = true;
    }
}
