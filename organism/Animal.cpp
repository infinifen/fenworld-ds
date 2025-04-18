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

    void Animal::action() {
        auto moves = getPotentialMoves();
        if (moves.empty()) {
            world.log(LogLevel::WARNING, "No move candidates found, not making a move this turn");
            return;
        }
        auto newPosition = RngUtil::randomFromVec(moves, world.rng);

        std::stringstream ss;
        ss << name() << " moving to " << newPosition;
        world.log(LogLevel::INFO, ss.str());

        moveTo(newPosition);
        world.findAndResolveCollision(this);
        Organism::action();
    }

    std::optional<XYCoords> Animal::getPossibleChildSpace() {
        auto pos = world.adjacentSquares({getX(), getY()});
        std::erase_if(pos, [&](auto& xy) { return world.findAt(xy).has_value(); });
        if (pos.empty()) {
            return std::nullopt;
        }
        return RngUtil::randomFromVec(pos, world.rng);
    }

    void Animal::onCollide(Organism &attacker) {
        if (attacker.getSpecies() == getSpecies()) {
            attacker.revertPosition();
            if (attacker.getAge() < 1 || getAge() < 1) {
                world.log(LogLevel::INFO, "Parent is too young; no child will be spawned");
                return;
            }

            std::optional<XYCoords> childPosition = getPossibleChildSpace();
            if (!childPosition.has_value()) {
                world.log(LogLevel::WARNING, "No suitable place for child spawn; no child will be spawned!");
                return;
            }

            std::stringstream ss;
            ss << name() << " spawning child at " << childPosition.value();
            world.log(LogLevel::INFO, ss.str());

            makeChild(childPosition.value());
        } else {
            Organism::onCollide(attacker);
        }
    }
}
