//
// Created by fen on 18/04/25.
//

#ifndef SHEEP_H
#define SHEEP_H
#include "../Animal.h"


namespace fen::fenworld::organism {
    class Sheep final : public Animal {
    public:
        Sheep(const XYCoords &position, int age, World &world);
        Sheep(World& world);

        std::string name() override;

        std::string getSpecies() const override;

        char drawCharacter() override;

        Sheep *makeChild(XYCoords pos) override;
    };

    inline Sheep::Sheep(const XYCoords &position, int age, World &world)
        : Animal(4, 4, position, age, world) {
    }

    inline Sheep::Sheep(World &world): Animal(world) {
    }

    inline std::string Sheep::name() {
        return "Sheep";
    }

    inline std::string Sheep::getSpecies() const {
        return "animal.sheep";
    }

    inline char Sheep::drawCharacter() {
        return 'S';
    }

    inline Sheep *Sheep::makeChild(XYCoords pos) {
        return new Sheep(pos, 0, world);
    }
}

#endif //SHEEP_H
