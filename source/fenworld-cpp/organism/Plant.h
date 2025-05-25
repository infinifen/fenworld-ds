//
// Created by fen on 19/04/25.
//

#ifndef PLANT_H
#define PLANT_H
#include "Organism.h"


namespace fen::fenworld::organism {
    class Plant : public Organism {
    protected:
        Plant(World &world, float sp);

        float seedProbability;

        virtual void trySeed();
        virtual void seed();

    public:
        Plant(int strength, const XYCoords &position, int age, World &world, float seedProbability)
            : Organism(0, strength, position, age, world), seedProbability(seedProbability) {
        }
        ~Plant() override = default;

        void action(WorldAction action) override;
        void onCollide(Organism &attacker) override;
    };
}

#endif //PLANT_H
