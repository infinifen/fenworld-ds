//
// Created by fen on 21/04/25.
//

#include "Human.h"
#include <iostream>

namespace fen::fenworld::organism {
    int Human::getMinStrength() const {
        return std::max(5, 5 + abilityCooldown);
    }

    Human::Human(const XYCoords &position, int age, World &world): Animal(4, 5, position, age, world),
                                                                   abilityCooldown(-5) {
    }

    Human::Human(World &world): Animal(world), abilityCooldown(-5) {
    }

    std::optional<XYCoords> Human::getPossibleChildSpace() {
        return std::nullopt;
    }

    std::vector<XYCoords> Human::getPotentialMoves() {
        return {};
    }

    std::string Human::name() {
        return "Human";
    }

    std::string Human::getSpecies() const {
        return "animal.human";
    }

    char Human::drawCharacter() {
        return '@';
    }

    Organism * Human::makeChild(XYCoords pos) {
        return nullptr;
        // throw std::runtime_error("Human cannot have children");
    }

    int Human::getStrength() const {
        return std::max(getMinStrength(), strength);
    }

    void Human::onCollide(Organism &attacker) {
        // skip the animal-specific stuff (reproduction) entirely
        Organism::onCollide(attacker); // NOLINT(*-parent-virtual-call)
    }

    void Human::action(WorldAction action) {
        XYCoords displacement = {0, 0};
        if (action & WorldAction::GO_DOWN) {
            displacement += {0, 1};
        }
        if (action & WorldAction::GO_UP) {
            displacement += {0, -1};
        }
        if (action & WorldAction::GO_LEFT) {
            displacement += {-1, 0};
        }
        if (action & WorldAction::GO_RIGHT) {
            displacement += {1, 0};
        }
        if (action & WorldAction::ABILITY) {
            if (abilityCooldown <= -5) {
                world.organismLog(LogLevel::INFO, this, "Using human ability: Magic Elixir");
                abilityCooldown = MAX_ABILITY_COOLDOWN;
            } else {
                world.organismLog(LogLevel::WARNING, this, "Cannot use human ability; it's on cooldown");
                abilityCooldown--;
            }
        } else {
            abilityCooldown--;
        }
        XYCoords newPos = position + displacement;
        if (!world.isSquareValid(newPos)) {
            world.organismLog(LogLevel::WARNING, this,
                      "Chosen human movement square is invalid. No movement will be performed this turn.");
            return;
        }
        moveTo(newPos);
        world.findAndResolveCollision(this);
        Organism::action(action); // NOLINT(*-parent-virtual-call)
    }

    void Human::serialize(std::ostream &os) {
        os << initiative << " " << strength << " " << age << " " << position.x() << " " << position.y() << " ";
        os << returnPosition.x() << " " << returnPosition.y() << " " << abilityCooldown << std::endl;
    }

    void Human::deserialize(std::istream &is) {
        int x, y, rx, ry;
        is >> initiative >> strength >> age >> x >> y >> rx >> ry >> abilityCooldown;
        position = {x, y};
        returnPosition = {rx, ry};
        valid = true;
    }
}
