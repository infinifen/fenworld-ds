//
// Created by fen on 28/03/25.
//

#ifndef FENWORLD_CPP_ANIMAL_H
#define FENWORLD_CPP_ANIMAL_H


#include <vector>
#include "../XYCoords.h"
#include "Organism.h"

namespace fen::fenworld::organism {
    class Animal : public Organism {
    protected:
        virtual std::vector<XYCoords> getPotentialMoves();

    public:
        ~Animal() override = default;
        Animal() = delete;

        Animal(int initiative, int strength, const XYCoords &position, int age, World &world)
            : Organism(initiative, strength, position, age, world) {
        }

        void onCollide(Organism &attacker) override;

        void action(WorldAction action) override;
    };
}


#endif //FENWORLD_CPP_ANIMAL_H
