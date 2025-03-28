//
// Created by fen on 28/03/25.
//

#ifndef FENWORLD_CPP_ANIMAL_H
#define FENWORLD_CPP_ANIMAL_H


#include <vector>
#include "../XYCoords.h"
#include "Organism.h"

namespace fen::fenworld::organism {
    class Animal : Organism {
    protected:
        std::vector<XYCoords> getPotentialMoves() {
            return this->world.adjacentSquares(this->position);
        }
    };
}


#endif //FENWORLD_CPP_ANIMAL_H
