//
// Created by fen on 19/04/25.
//

#ifndef TURTLE_H
#define TURTLE_H
#include "../Animal.h"

namespace fen::fenworld::organism {

    class Turtle final : public Animal {
        inline const static float MOVE_PROBABILITY = 0.25;

    public:
        Turtle(const XYCoords &position, int age, World &world);
        Turtle(World &world);

        std::string name() override;

        std::string getSpecies() const override;

        char drawCharacter() override;

        Organism *makeChild(XYCoords pos) override;

        void onCollide(Organism &attacker) override;

    protected:
        std::vector<XYCoords> getPotentialMoves() override;
    };

}

#endif //TURTLE_H
