//
// Created by fen on 20/04/25.
//

#ifndef DANDELION_H
#define DANDELION_H
#include "../Plant.h"

namespace fen::fenworld::organism {
    class Dandelion final : public Plant {
    public:
        Dandelion(const XYCoords &position, int age, World &world)
            : Plant(0, position, age, world, 0.12) {
        }

        explicit Dandelion(World& world): Plant(world, 0.12) {
        }

        std::string name() override;

        std::string getSpecies() const override;

        char drawCharacter() override;

        void action(WorldAction action) override;
    };

    inline std::string Dandelion::name() {
        return "Dandelion";
    }

    inline std::string Dandelion::getSpecies() const {
        return "plant.dandelion";
    }

    inline char Dandelion::drawCharacter() {
        return 'd';
    }

    inline void Dandelion::action(WorldAction action) {
        trySeed();
        trySeed();
        Plant::action(action); // third attempt happens here
    }
}

#endif //DANDELION_H
