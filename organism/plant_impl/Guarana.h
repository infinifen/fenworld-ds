//
// Created by fen on 20/04/25.
//

#ifndef GUARANA_H
#define GUARANA_H
#include "../Plant.h"

namespace fen::fenworld::organism {

    class Guarana : public Plant {
    public:
        Guarana(const XYCoords &position, int age, World &world)
            : Plant(0, position, age, world, 0.3) {
        }

        explicit Guarana(World& world): Plant(world, 0.3) {
        }

        std::string name() override;

        std::string getSpecies() const override;

        char drawCharacter() override;

        Organism * makeChild(XYCoords pos) override;

        void onCollide(Organism &attacker) override;

        static const inline int GUARANA_STRENGTH_INCREASE = 3;
    };

    inline std::string Guarana::name() {
        return "Guarana";
    }

    inline std::string Guarana::getSpecies() const {
        return "plant.guarana";
    }

    inline char Guarana::drawCharacter() {
        return 'g';
    }

    inline Organism * Guarana::makeChild(XYCoords pos) {
        return new Guarana(pos, 0, world);
    }

    inline void Guarana::onCollide(Organism &attacker) {
        attacker.increaseStrength(GUARANA_STRENGTH_INCREASE);
        Plant::onCollide(attacker);
    }
}

#endif //GUARANA_H
