//
// Created by fen on 19/04/25.
//

#ifndef FOX_H
#define FOX_H
#include "../Animal.h"

namespace fen::fenworld::organism {
    class Fox final : public Animal {
    public:
        Fox(const XYCoords &position, int age, World &world);

        Fox(World& world);

        std::string name() override;

        std::string getSpecies() const override;

        char drawCharacter() override;

        Organism *makeChild(XYCoords pos) override;

    protected:
        std::vector<XYCoords> getPotentialMoves() override;
    };
}

#endif //FOX_H
