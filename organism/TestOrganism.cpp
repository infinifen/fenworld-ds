//
// Created by fen on 28/03/25.
//

#include "TestOrganism.h"

namespace fen::fenworld::organism {
    std::string TestOrganism::name() {
        return "le test organism";
    }

    std::string TestOrganism::getSpecies() const {
        return "testOrganism";
    }

    Organism *TestOrganism::makeChild(XYCoords pos) {
        throw;
    }


    void TestOrganism::action(WorldAction action) {
        world.organismLog(LogLevel::DEBUG, this, "test organism action");
    }

    void TestOrganism::onCollide(Organism &attacker) {
        world.organismLog(LogLevel::DEBUG, this, "test organism collision");
    }

    void TestOrganism::draw() {

    }

    TestOrganism::TestOrganism(int initiative, int strength, XYCoords position, int age, World &world) : Organism(initiative,
                                                                                                             strength,
                                                                                                             position, age,
                                                                                                             world) {
        world.organismLog(LogLevel::DEBUG, this, "test organism constructed woaw");
    }
}