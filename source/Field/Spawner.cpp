#include "Field/Spawner.hpp"

#include "Controllers/RandomController.hpp"
#include "Field/Factory.hpp"
#include "Field/Field.hpp"
#include "Robots/Robot.hpp"

#include <memory>
#include <stdexcept>
#include "utility"

void Spawner::spawnRobot(Field& field, Faction faction, Rank rank) {
    spawnRobot(field, faction, rank, field.findRobotPlacement());
}

void Spawner::spawnFactory(Field& field, const FactoryConfig& config) {
    spawnFactory(field, config, field.findFactoryPlacement());
}

void Spawner::populate(Field& field, const LevelConfig& config) {
    if (config.enemyCount < 0 ||
        config.teammateCount < 0 ||
        config.factoryCount < 0) {
            throw std::invalid_argument("Entity counts must be non-negative");
    }

    if (config.enemyRank < Rank::Scrapper ||
        config.enemyRank > Rank::Overlord) {
            throw std::invalid_argument("Invalid enemy rank");
    }

    if (config.factoryCount > 0) {
        config.factoryConfig.validate();
    } 

    if (!field.getAllRobots().empty() ||
        !field.getAllFactories().empty()) {
            throw std::logic_error("Field has already benn populated");
    }

    for (int i = 0; i < config.factoryCount; ++i) {
        spawnFactory(field, config.factoryConfig);
    }

    spawnRobot(field, Faction::Player, Rank::Scrapper);

    for (int i = 0; i < config.enemyCount; ++i) {
        spawnRobot(field, Faction::Enemy, config.enemyRank);
    }

    for (int i = 0; i < config.teammateCount; ++i) {
        spawnRobot(field, Faction::Teammate, Rank::Scrapper);
    }
}

void Spawner::spawnRobot(Field& field, Faction faction, Rank rank, const Point& position) {
    if (!field.isPassable(position)) {
        throw std::runtime_error("Invalid robot position");
    }

    auto robot = std::make_unique<Robot>(faction, position, rank);

    if (faction != Faction::Player) {
        robot->setController(std::make_unique<RandomController>());
    }

    if (!field.addRobot(std::move(robot))) {
        throw std::runtime_error("Failed to place a starting robot");
    }
}

void Spawner::spawnFactory(Field& field, const FactoryConfig& config, const Point& position) {
    if (!field.insideField(position)) {
        throw std::runtime_error("Invalid factory position");
    }

    auto factory = std::make_unique<Factory>(position, config);

    if (!field.addFactory(std::move(factory))) {
        throw std::runtime_error("Failed to place a starting factory");
    }
}