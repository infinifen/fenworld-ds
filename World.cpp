//
// Created by fen on 25/03/25.
//

#include <algorithm>
#include <optional>
#include <iostream>
#include "World.h"

#include <format>
#include <functional>
#include <sstream>
#include <utility>
#include <nds/interrupts.h>

#include "LogLevel.h"
#include "XYCoords.h"
#include "organism/animal_impl/Human.h"

namespace fen::fenworld {
    World::World(int width, int height, std::shared_ptr<AbstractLogger> &logger,
                 organism::OrganismFactory &&fact)
        : width(width), height(height), rng(), fact(fact) {
        this->organisms = std::vector<organism::Organism *>();
        this->logger = logger;
    }

    World::World(World &&other) noexcept: width(other.width), height(other.height), rng(RngUtil(other.rng)),
                                          logger(std::move(other.logger)), fact(std::move(other.fact)),
                                          organisms(std::move(other.organisms)), deadOrganisms(std::move(other.deadOrganisms))
    {

    }

    std::optional<organism::Organism *> World::findAt(XYCoords xy) {
        return findAt(xy, [&](auto _) { return true; });
    }

    std::optional<organism::Organism *> World::findAt(XYCoords xy,
                                                      const std::function<bool(const organism::Organism *)> &pred) {
        auto found = std::ranges::find_if(this->organisms, [&](const organism::Organism *o) {
            return o->getPosition() == xy && pred(o);
        });
        return found == this->organisms.end() ? std::nullopt : std::make_optional<organism::Organism *>(*found);
    }

    std::vector<XYCoords> World::adjacentSquares(XYCoords coords) const {
        std::vector<XYCoords> candidates = {
            {-1, -1},
            {0, -1},
            {1, -1},
            {-1, 0},
            {1, 0},
            {-1, 1},
            {0, 1},
            {1, 1},
        };
        std::ranges::for_each(candidates, [&](XYCoords &xy) { xy += coords; });
        // return std::ranges::views::filter(candidates, [&](auto a) {return true;});
        std::erase_if(candidates, [&](auto a) {
            return !this->isSquareValid(a);
        });
        return candidates;
    }

    int World::getHeight() const {
        return height;
    }

    RngUtil &World::getRng() {
        return rng;
    }

    int World::getWidth() const {
        return width;
    }

    World::~World() {
        for (auto o : organisms) {
            delete o;
        }
    }

    const std::vector<organism::Organism *> &World::getOrganisms() const {
        return organisms;
    }

    bool World::isSquareValid(XYCoords xy) const {
        return xy.x() >= 0 && xy.y() >= 0 && xy.x() < this->width && xy.y() < this->height;
    }

    void World::doRound(WorldAction action) {
        logger->roundStart();
        log(LogLevel::INFO, "world: starting round");
        std::ranges::sort(organisms, organism::Organism::compareByMoveOrder);
        // copy the organism vector as the original can get changed during iteration due to new organisms being added
        auto organismsCopy = std::vector(organisms);
        for (auto organism: organismsCopy) {
            bool dead = false;
            for (auto deadOrg : deadOrganisms) {
                if (organism == deadOrg) {
                    dead = true;
                    break;
                }
            }
            if (dead) {
                // this organism is already dead; don't do anything with it
                log(LogLevel::DEBUG, "ignoring dead organism");
                continue;
            }
            // std::stringstream ss;
            // ss << organism->name() << " at " << organism->getPosition() << " is acting now";
            // log(LogLevel::INFO, ss.str());
            organism->action(action);
        }
        log(LogLevel::DEBUG, "processing dead organisms");
        processDeadOrganisms();
    }

    std::shared_ptr<AbstractLogger> World::getLogger() const {
        return logger;
    }

    void World::processDeadOrganisms() {
        for (auto organism: deadOrganisms) {
            delete organism;
        }
        deadOrganisms.clear();
    }

    void World::log(LogLevel lvl, const std::string &msg) {
        logger->worldLog(lvl, msg);
    }

    void World::organismLog(LogLevel lvl, organism::Organism *organism, const std::string &msg) {
        logger->organismLog(lvl, organism, msg);
    }

    void World::registerOrganism(organism::Organism *org) {
        if (!org->isValid()) {
            // throw std::runtime_error("uninitialized organism passed to registerOrganism");
        }
        this->organisms.push_back(org);
    }

    void World::kill(organism::Organism &organism) {
        // std::stringstream ss;
        // ss << "Killing " << organism.name() << " at " << organism.getPosition() << ", aged " << organism.getAge();
        // log(LogLevel::INFO, ss.str());
        deadOrganisms.push_back(&organism);
        organisms.erase(std::ranges::find(organisms, &organism));
    }

    void World::findAndResolveCollision(organism::Organism *animal) {
        auto defendingOrganism = findAt(animal->getPosition(), [&](auto o) { return o != animal; });
        if (defendingOrganism) {
            // std::stringstream ss;
            // ss << "Collision [atk: " << animal->name() << ", def: " << defendingOrganism.value()->name() <<
            //         "] detected at " << animal->getPosition();
            // log(LogLevel::INFO, ss.str());
            defendingOrganism.value()->onCollide(*animal);
        }
    }

    void World::randomize(float fillFactor) {
        for (auto organism: organisms) {
            delete organism;
        }
        organisms.clear();
        std::vector<XYCoords> freeSquares;
        for (int i = 0; i < this->width; i++) {
            for (int j = 0; j < this->height; j++) {
                freeSquares.push_back({i, j});
            }
        }
        int squaresToFill = width * height * fillFactor;
        std::vector<XYCoords> randomSquares;
        for (int i = 0; i < squaresToFill; i++) {
            auto squareIdx = rand() % freeSquares.size();
            auto xy = freeSquares[squareIdx];
            freeSquares.erase(freeSquares.begin() + squareIdx);
            randomSquares.push_back(xy);
        }
        // reserve last square for human
        for (auto xy: randomSquares | std::views::take(randomSquares.size() - 1)) {
            auto species = randomSpecies();
            fact.createOrganism(species, xy, 0, *this);
        }
        new organism::Human(randomSquares.back(), 0, *this);
    }

    void World::serialize(std::ostream &os) {
        os << "width " << width << std::endl << "height " << height << std::endl;
        for (auto organism: organisms) {
            os << "organism " << organism->getSpecies() << std::endl;
            organism->serialize(os);
        }
    }

    const std::string World::randomSpecies() {
        auto species = fact.registeredSpawnableSpecies();
        return rng.randomFromVec(species);
    }

    const organism::OrganismFactory &World::getFact() const {
        return fact;
    }

    std::shared_ptr<World> World::deserialize(std::istream &is, std::shared_ptr<AbstractLogger> logger,
                                              organism::OrganismFactory &&factory) {
        int newWidth = 0, newHeight = 0, requiredWorldParameters = 3;
        std::mt19937 newRng;
        while (requiredWorldParameters > 0) {
            std::string directive;
            is >> directive;
            if (directive == "width") {
                requiredWorldParameters--;
                is >> newWidth;
            }

            if (directive == "height") {
                requiredWorldParameters--;
                is >> newHeight;
            }

            if (directive == "organism") {
                // throw std::runtime_error("can't add organism before world init");
            }
        }
        auto world = std::make_shared<World>(newWidth, newHeight, logger, std::move(factory));
        world->deserializeOrganisms(is);

        return world;
    }

    std::shared_ptr<World> World::deserialize(std::istream &is, World oldWorld) {
        return deserialize(is, oldWorld.logger, std::move(oldWorld.fact));
    }

    void World::deserializeOrganisms(std::istream &is) {
        while (!is.eof()) {
            std::string directive;
            is >> directive;
            if (directive != "organism") continue;
            std::string species;
            is >> species;
            auto maybeOrg = getFact().createUnitializedOrganism(species, *this);
            if (!maybeOrg) {
                // std::stringstream ss;
                // ss << "unrecognized species " << species << "in save file!";
                // log(LogLevel::ERROR, ss.str());
                continue;
            }


            std::string line;
            is.ignore();
            std::getline(is, line);
            std::stringstream lss = std::stringstream(line);
            lss.seekg(0, std::ios::beg);
            maybeOrg.value()->deserialize(lss);
            registerOrganism(*maybeOrg);
        }
    }
}
