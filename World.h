//
// Created by fen on 25/03/25.
//

#ifndef FENWORLD_CPP_WORLD_H
#define FENWORLD_CPP_WORLD_H

#include <functional>
#include <memory>
#include <set>
#include <vector>

#include "AbstractLogger.h"
#include "LogLevel.h"
#include "rngutil.h"
#include "WorldAction.h"

namespace fen::fenworld {
    class World;
}

#include "organism/Organism.h"
#include "XYCoords.h"
#include "organism/OrganismFactory.h"
#include <optional>
#include <random>


namespace fen::fenworld {
    class World {
        std::vector<organism::Organism *> organisms;
        std::set<organism::Organism *> deadOrganisms;
        int width;
        int height;
        RngUtil<std::mt19937> rng;
        std::shared_ptr<AbstractLogger> logger;
        organism::OrganismFactory fact;
        void deserializeOrganisms(std::istream& is);

        void processDeadOrganisms();
        void log(LogLevel lvl, const std::string& msg);

    public:
        const organism::OrganismFactory &getFact() const;
        std::shared_ptr<AbstractLogger> getLogger() const;
        World(int width, int height, std::mt19937&& rng, std::shared_ptr<AbstractLogger>& logger, organism::OrganismFactory&& fact);

        // World(const World &other);

        World(World&& other) noexcept;
        World() = delete;
        ~World();

        const std::vector<organism::Organism *> &getOrganisms() const;

        int getWidth() const;

        int getHeight() const;

        RngUtil<std::mt19937>& getRng();

        std::optional<organism::Organism *> findAt(XYCoords xy);

        std::optional<organism::Organism *> findAt(XYCoords xy, const std::function<bool(const organism::Organism *)> &pred);

        std::vector<XYCoords> adjacentSquares(XYCoords coords) const;

        bool isSquareValid(XYCoords xy) const;

        void doRound(WorldAction action);

        void organismLog(LogLevel lvl, organism::Organism* organism, const std::string &msg);

        void registerOrganism(organism::Organism* org);

        void kill(organism::Organism &organism);

        void findAndResolveCollision(organism::Organism * animal);

        void randomize(float fillFactor);

        void serialize(std::ostream& os);

        const std::string randomSpecies();

        static std::shared_ptr<World> deserialize(std::istream &is, std::shared_ptr<AbstractLogger> logger,
                                                  organism::OrganismFactory&& factory);
        static std::shared_ptr<World> deserialize(std::istream &is, World oldWorld);
    };
} // fenworld

#endif //FENWORLD_CPP_WORLD_H
