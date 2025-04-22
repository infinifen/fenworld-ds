//
// Created by fen on 19/04/25.
//

#ifndef GRASS_H
#define GRASS_H
#include "../Plant.h"

namespace fen::fenworld::organism {
    class Grass final : public Plant {
    public:
        Grass(const XYCoords &position, int age, World &world)
            : Plant(0, position, age, world, 0.4) {
        }

        explicit Grass(World& world): Plant(world, 0.4) {
        }

        std::string name() override;

        std::string getSpecies() const override;

        char drawCharacter() override;

        Organism* makeChild(XYCoords pos) override;
    };

    inline std::string Grass::name() {
        return "Grass";
    }

    inline std::string Grass::getSpecies() const {
        return "plant.grass";
    }

    inline char Grass::drawCharacter() {
        return '*';
    }

    inline Organism* Grass::makeChild(XYCoords pos) {
        return new Grass(pos, 0, world);
    }
}
#endif //GRASS_H
