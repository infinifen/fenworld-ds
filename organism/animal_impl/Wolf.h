//
// Created by fen on 18/04/25.
//

#ifndef WOLF_H
#define WOLF_H
#include "../Animal.h"


namespace fen::fenworld::organism {
    class Wolf final : public Animal {
    public:
        Wolf(const XYCoords &position, int age, World &world);
        Wolf(World &world);

        std::string name() override;

        std::string getSpecies() const override;

        char drawCharacter() override;

        Wolf *makeChild(XYCoords pos) override;
    };

    inline Wolf::Wolf(const XYCoords &position, int age, World &world)
        : Animal(5, 9, position, age, world) {
    }

    inline Wolf::Wolf(World &world) : Animal(world) {
    }

    inline std::string Wolf::name() {
        return "Wolf";
    }

    inline std::string Wolf::getSpecies() const {
        return "animal.wolf";
    }

    inline char Wolf::drawCharacter() {
        return 'W';
    }

    inline Wolf *Wolf::makeChild(XYCoords pos) {
        return new Wolf(pos, 0, world);
    }
}

#endif //WOLF_H
