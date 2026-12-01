#include "core/Spawner.hpp"

#include "Controllers/PlayerController.hpp"
#include "Controllers/RandomController.hpp"
#include "core/Factory.hpp"
#include "core/Field.hpp"
#include "core/Robot.hpp"

#include <memory>
#include <stdexcept>
#include "utility"

namespace {

void spawnRobot(Field& field, Faction faction, Rank rank, std::unique_ptr<Controller> controller) {
    const Point position = field.findRobotPlacement();

    auto robot = std::make_unique<Robot>(faction, position, rank);
    robot->setController(std::move(controller));

    if (!field.addRobot(std::move(robot))) {
        throw std::runtime_error("Failed to place a starting robot");
    }
}

}

void Spawner::populate(Field& field, const LevelConfig& config) {
    if (config.enemyCount < 0 || config.teammateCount < 0) {
        throw std::invalid_argument("Starting robot counts must be non-negative");
    }

    if (config.spawnFactory) {
        const Point position = field.findFactoryPlacement();

        if (position != Point{-1, -1}) {
            auto factory = std::make_unique<Factory>(position, config.factoryCooldown);

            if (!field.addFactory(std::move(factory))) {
                throw std::runtime_error("Failed to place the starting factory");
            }
        }
    }

    spawnRobot(field, Faction::Player, Rank::Scrapper, std::make_unique<PlayerController>());

    for (int i = 0; i < config.enemyCount; ++i) {
        spawnRobot(field, Faction::Enemy, config.enemyRank, std::make_unique<RandomController>());
    }

    for (int i = 0; i < config.teammateCount; ++i) {
        spawnRobot(field, Faction::Teammate, Rank::Scrapper, std::make_unique<RandomController>());
    }
}