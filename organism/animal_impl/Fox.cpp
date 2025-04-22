//
// Created by fen on 19/04/25.
//

#include "Fox.h"

namespace fen::fenworld::organism {
    std::string Fox::name() {
        return "Fox";
    }

    std::string Fox::getSpecies() const {
        return "animal.fox";
    }

    char Fox::drawCharacter() {
        return 'F';
    }

    Organism * Fox::makeChild(XYCoords pos) {
        return new Fox(pos, 0, world);
    }

    std::vector<XYCoords> Fox::getPotentialMoves() {
        auto moves = Animal::getPotentialMoves();
        std::erase_if(moves, [&](XYCoords& xy) {
            return world.findAt(xy, [&](auto o) { return o->getStrength() > getStrength(); }).has_value();
        });
        return moves;
    }
}
