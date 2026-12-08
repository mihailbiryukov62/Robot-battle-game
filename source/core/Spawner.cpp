#include "core/Spawner.hpp"

#include "Controllers/PlayerController.hpp"
#include "Controllers/RandomController.hpp"
#include "core/Factory.hpp"
#include "core/Field.hpp"
#include "core/Robot.hpp"

#include <memory>
#include <stdexcept>
#include "utility"

void Spawner::spawnRobot(Field& field, Faction faction, Rank rank, std::unique_ptr<Controller> controller) {
    const Point position = field.findRobotPlacement();
    auto robot = std::make_unique<Robot>(faction, position, rank);
    robot->setController(std::move(controller));

    if (!field.addRobot(std::move(robot))) {
        throw std::runtime_error("Failed to place a starting robot");
    }
}

void Spawner::spawnFactory(Field& field, const FactoryConfig& config) {
    const Point position = field.findFactoryPlacement();

    if (!field.insideField(position)) {
        throw std::runtime_error("No suitable position for factory");
    }

    auto factory = std::make_unique<Factory>(position, config);

    if (!field.addFactory(std::move(factory))) {
        throw std::runtime_error("Failed to place a starting factory");
    }
}

void Spawner::populate(Field& field, const LevelConfig& config, InputHandler& input) {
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

    spawnRobot(field, Faction::Player, Rank::Scrapper, std::make_unique<PlayerController>(input));

    for (int i = 0; i < config.enemyCount; ++i) {
        spawnRobot(field, Faction::Enemy, config.enemyRank, std::make_unique<RandomController>());
    }

    for (int i = 0; i < config.teammateCount; ++i) {
        spawnRobot(field, Faction::Teammate, Rank::Scrapper, std::make_unique<RandomController>());
    }
}