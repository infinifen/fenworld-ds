//
// Created by fen on 21/04/25.
//

#ifndef HUMAN_H
#define HUMAN_H
#include "../Animal.h"

namespace fen::fenworld::organism {

    class Human : public Animal {
        int abilityCooldown;
        static const inline int MAX_ABILITY_COOLDOWN = 5;

        int getMinStrength() const;

    public:
        Human(const XYCoords &position, int age, World &world);
        Human(World& world);

    protected:
        std::optional<XYCoords> getPossibleChildSpace() override;

        std::vector<XYCoords> getPotentialMoves() override;

    public:
        std::string name() override;

        std::string getSpecies() const override;

        char drawCharacter() override;

        Organism * makeChild(XYCoords pos);

        int getStrength() const override;

        void onCollide(Organism &attacker) override;

        void action(WorldAction action) override;

        void serialize(std::ostream &os) override;

        void deserialize(std::istream& is) override;
    };

}

#endif //HUMAN_H
