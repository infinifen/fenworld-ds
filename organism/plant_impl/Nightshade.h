//
// Created by fen on 20/04/25.
//

#ifndef NIGHTSHADE_H
#define NIGHTSHADE_H
#include "../Plant.h"

namespace fen::fenworld::organism {

    class Nightshade : public Plant {
    public:
        Nightshade(const XYCoords &position, int age, World &world)
            : Plant(10, position, age, world, 0.05) {
        }

        std::string name() override;

        std::string getSpecies() const override;

        char drawCharacter() override;

        Organism * makeChild(XYCoords pos) override;

        void onCollide(Organism &attacker) override;

        Nightshade() = delete;
    };

    inline std::string Nightshade::name() {
        return "Nightshade";
    }

    inline std::string Nightshade::getSpecies() const {
        return "plant.nightshade";
    }

    inline char Nightshade::drawCharacter() {
        return 'x';
    }

    inline Organism * Nightshade::makeChild(XYCoords pos) {
        return new Nightshade(pos, 0, world);
    }

    inline void Nightshade::onCollide(Organism &attacker) {
        world.kill(attacker);
    }
}

#endif //NIGHTSHADE_H
