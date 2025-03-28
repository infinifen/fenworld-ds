//
// Created by fen on 28/03/25.
//

#ifndef FENWORLD_CPP_TESTORGANISM_H
#define FENWORLD_CPP_TESTORGANISM_H

#include "Organism.h"

namespace fen::fenworld::organism {
    class TestOrganism : Organism {
    public:
        TestOrganism(int initiative, int strength, XYCoords position, int age, World &world);

    private:
        const std::string name() override;

        void draw() override;

        void action() override;

        void onCollide(World &world, Organism &organism) override;
    };
}

#endif //FENWORLD_CPP_TESTORGANISM_H
