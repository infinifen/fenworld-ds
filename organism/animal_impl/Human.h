//
// Created by fen on 21/04/25.
//

#ifndef HUMAN_H
#define HUMAN_H
#include "../Animal.h"

namespace fen::fenworld::organism {

    class Human : Animal {
        int abilityCooldown;
        static const inline int MAX_ABILITY_COOLDOWN = 5;

        int getMinStrength() const;

    public:
        Human() = delete;

        Human(const XYCoords &position, int age, World &world);

    protected:
        std::optional<XYCoords> getPossibleChildSpace() override;

        std::vector<XYCoords> getPotentialMoves() override;

    public:
        std::string name() override;

        std::string getSpecies() const override;

        char drawCharacter() override;

        Organism * makeChild(XYCoords pos) = 0;

        int getStrength() const override;

        void onCollide(Organism &attacker) override;

        void action(WorldAction action) override;
    };

}

#endif //HUMAN_H
