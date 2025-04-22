//
// Created by fen on 19/04/25.
//

#ifndef ANTELOPE_H
#define ANTELOPE_H
#include "../Animal.h"

namespace fen::fenworld::organism {

    class Antelope final : public Animal {
        std::optional<XYCoords> getPossibleRunawaySpace();
        inline const static float RUNAWAY_CHANCE = 0.5;
    protected:
        std::vector<XYCoords> getPotentialMoves() override;

    public:
        Antelope(const XYCoords &position, int age, World &world);

        Antelope(World& world);

        std::string name() override;

        std::string getSpecies() const override;

        char drawCharacter() override;

        Organism * makeChild(XYCoords pos) override;

        void onCollide(Organism &attacker) override;
    };

}

#endif //ANTELOPE_H
