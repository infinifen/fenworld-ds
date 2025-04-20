//
// Created by fen on 19/04/25.
//

#ifndef PLANT_H
#define PLANT_H
#include "Organism.h"


namespace fen::fenworld::organism {
    class Plant : public Organism {
    protected:
        float seedProbability;
        virtual void trySeed();
        virtual void seed();

    public:
        Plant(int strength, const XYCoords &position, int age, World &world, float seedProbability)
            : Organism(0, strength, position, age, world), seedProbability(seedProbability) {
        }
        ~Plant() override = default;
        Plant() = delete;

        void action(WorldAction action) override;
        void onCollide(Organism &attacker) override;
    };
}

#endif //PLANT_H
