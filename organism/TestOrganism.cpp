//
// Created by fen on 28/03/25.
//

#include "TestOrganism.h"

namespace fen::fenworld::organism {
    const std::string TestOrganism::name() {
        return "le test organism";
    }


    void TestOrganism::action() {
        world.log("test organism action");
    }

    void TestOrganism::onCollide(World &world, Organism &organism) {
        world.log("test organism collision");
    }

    void TestOrganism::draw() {

    }

    TestOrganism::TestOrganism(int initiative, int strength, XYCoords position, int age, World &world) : Organism(initiative,
                                                                                                             strength,
                                                                                                             position, age,
                                                                                                             world) {
        world.log("test organism constructed woaw");
    }
}