#include "core/Factory.hpp"
#include "core/Robot.hpp"
#include "core/Field.hpp"
#include "Controllers/RandomController.hpp"
#include <algorithm>
#include <stdexcept>
#include <memory>
#include <utility>

Factory::Factory(const Point& position, const FactoryConfig& config) : 
    topLeftPosition(position),
    currentHP(config.maxHP),
    maxHP(config.maxHP),
    initRankForSpawn(config.initialRank),
    spawnCooldown(config.cooldown),
    spawnCooldownMax(config.cooldown),
    spawnCount(0),
    spawnsPerUpgrade(config.spawnsPerUpgrade)
{
    config.validate();
}


Point Factory::getPosition() const { return topLeftPosition; }
int Factory::getCurrentHP() const { return currentHP; }
int Factory::getMaxHP() const { return maxHP; }
bool Factory::isAlive() const { return currentHP > 0; }
void Factory::takeDamage(int damage) {
    if (damage < 0) {
        throw std::invalid_argument("Damage cannot be negative");
    }
    if (!isAlive()) return;
    currentHP = std::max(0, currentHP - damage);
}
Rank Factory::getCurrentSpawnRank() const { return initRankForSpawn; }
int Factory::getSpawnCooldown() const { return spawnCooldown; }
int Factory::getSpawnCooldowndMax() const { return spawnCooldownMax; }
int Factory::getSpawnCount() const { return spawnCount; }
int Factory::getSpawnPerUpgrade() const { return spawnsPerUpgrade; }
bool Factory::isOnCooldown() const { return spawnCooldown > 0; }
bool Factory::isMaxRank() const { return initRankForSpawn == Rank::Overlord; }

std::vector<Point> Factory::getOccupiedPoints() const {
    return {
        {topLeftPosition.x, topLeftPosition.y},
        {topLeftPosition.x, topLeftPosition.y + 1},
        {topLeftPosition.x + 1, topLeftPosition.y},
        {topLeftPosition.x + 1, topLeftPosition.y + 1}
    };
}
std::vector<Point> Factory::getPotentialSpawnPoints() const {
    return {
        {topLeftPosition.x - 1, topLeftPosition.y},
        {topLeftPosition.x - 1, topLeftPosition.y + 1},
        {topLeftPosition.x, topLeftPosition.y + 2},
        {topLeftPosition.x + 1, topLeftPosition.y + 2},
        {topLeftPosition.x + 2, topLeftPosition.y + 1},
        {topLeftPosition.x + 2, topLeftPosition.y},
        {topLeftPosition.x + 1, topLeftPosition.y - 1},
        {topLeftPosition.x, topLeftPosition.y - 1}
    };
}

bool Factory::contains(const Point& point) const {
    const std::vector<Point> occupiedPoints = getOccupiedPoints();
    for (const Point& cell : occupiedPoints) {
        if (point == cell) return true;
    }
    return false;
}

Rank Factory::getNextRank(Rank current) const {
    if (current == Rank::Overlord) {
        return Rank::Overlord;
    }
    return static_cast<Rank>(static_cast<int>(current) + 1);
}

bool Factory::spawnRobot(Field& field) {
    if (!isAlive()) {
        return false;
    }

    if (isOnCooldown()) {
        spawnCooldown--;
        return false;
    }

    Point spawnPoint = field.findSpawnPointForFactory(*this);
    if (spawnPoint == Point{-1, -1}) {
        return false;
    }

    auto newRobot = std::make_unique<Robot>(Faction::Enemy, spawnPoint, initRankForSpawn);
    newRobot->setController(std::make_unique<RandomController>());

    if (!field.addRobot(std::move(newRobot))) {
        return false;
    }

    spawnCooldown = spawnCooldownMax;

    spawnCount++;
    if (spawnCount >= spawnsPerUpgrade && !isMaxRank()) {
        initRankForSpawn = getNextRank(initRankForSpawn);
        spawnCount = 0;
    }

    return true;
}