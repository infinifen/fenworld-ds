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
        std::string name() override;

        std::string getSpecies() const override;

        Organism *makeChild(XYCoords pos) override;

    private:

        void draw() override;

        void action(WorldAction action) override;

        void onCollide(Organism &attacker) override;

    };
}

#endif //FENWORLD_CPP_TESTORGANISM_H
