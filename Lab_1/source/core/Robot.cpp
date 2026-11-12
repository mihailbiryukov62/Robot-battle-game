#include "core/Robot.hpp"
#include "core/Heal.hpp"
#include "core/AOE_Hit.hpp"
#include "core/LongHit.hpp"
#include "core/Teleportation.hpp"
#include "core/InputHandler.hpp"
#include <vector>
#include <stdexcept>
#include <string>

namespace {
    constexpr int INTERACT_ENERGY_COST = 3;
    constexpr int MOVE_ENERGY_COST = 1;
}

int Robot::nextID = 0;

Robot::Robot(Faction faction, Point position, Rank initRank) {
    ID = nextID++;
    this->faction = faction;
    this->rank = initRank;
    currentPosition = position;

    const RankData& initRankData = RANK_TABLE[static_cast<size_t>(initRank)];

    maxHP = currentHP = initRankData.maxHP;
    attackPower = initRankData.attackPower;
    maxEnergy = currentEnergy = initRankData.maxEnergy;
    currentXP = 0;
    requiredXP = initRankData.requiredXP;
    rewardXP = initRankData.rewardXP;
    maxSpeed = currentSpeed = initRankData.speed;
    is_alive = true;

    abilityChoise = true;
}

int Robot::getID() const { return ID; }
Faction Robot::getFaction() const { return faction; }
Rank Robot::getRank() const { return rank; }
const Point& Robot::getPosition() const { return currentPosition; }
int Robot::getCurrentXP() const { return currentXP; }
int Robot::getRequiredXP() const { return requiredXP; }
int Robot::getRewardXP() const { return rewardXP; }
int Robot::getMaxHP() const { return maxHP; }
int Robot::getCurrentHP() const { return currentHP; }
int Robot::getMaxEnergy() const { return maxEnergy; }
int Robot::getCurrentEnergy() const { return currentEnergy; }
bool Robot::isAlive() const { return is_alive; }
int Robot::getCurrentSpeed() const { return currentSpeed; }
int Robot::getMaxSpeed() const { return maxSpeed; }

int Robot::getAttackPower() const {
    int result = attackPower;
    for (const auto& s : statuses) {
        result = s->modifyAttackPower(result);
    }
    return result;
}

int Robot::countXPforNewRank() {
    return currentXP - requiredXP;
}

void Robot::rankUp() {
    if (rank == Rank::Overlord) return;

    currentXP = countXPforNewRank();

    rank = static_cast<Rank>(static_cast<int>(rank) + 1);
    const RankData& newRankData = RANK_TABLE[static_cast<size_t>(rank)];

    float percentHP = static_cast<float>(currentHP) / maxHP;
    float percentEnergy = static_cast<float>(currentEnergy) / maxEnergy;
    float percentSpeed = static_cast<float>(currentSpeed) / maxSpeed;

    maxHP = newRankData.maxHP;
    currentHP = static_cast<int>(maxHP * percentHP);

    maxEnergy = newRankData.maxEnergy;
    currentEnergy = static_cast<int>(maxEnergy * percentEnergy);

    maxSpeed = newRankData.speed;
    currentSpeed = static_cast<int>(maxSpeed * percentSpeed);

    attackPower = newRankData.attackPower;
    requiredXP = newRankData.requiredXP;

    abilityChoise = true;
}

void Robot::gainXP(int bonusXP) {
    if (bonusXP < 0) {
        throw std::invalid_argument("Bonus XP cannot be negative");
    }

    currentXP += bonusXP;
    if (currentXP >= requiredXP) {
        rankUp();
    }
}

void Robot::setPosition(const Point& newPosition) {
    currentPosition = newPosition;
}

void Robot::takeDamage(int damage) {
    if (damage < 0) throw std::invalid_argument("Damage cannot be negative");
    if (!is_alive) return;

    damage = applyStatusesToDamage(damage);
    if (damage <= 0) return;

    currentHP = std::max(0, currentHP - damage);
    if (currentHP == 0) is_alive = false;
}

void Robot::heal(int heal) {
    if (heal < 0) {
        throw std::invalid_argument("Heal cannot be negative");
    }
    if (!is_alive) {
        return;
    }
    currentHP = std::min(maxHP, currentHP + heal);
}

bool Robot::spendEnergy(int cost) {
    if (cost < 0) {
        throw std::invalid_argument("Cost cannot be negative");
    }
    if (cost > currentEnergy) {
        return false;
    } else {
        currentEnergy -= cost;
        return true;
    }
}

void Robot::restoreEnergy(int restoreValue) {
    if (restoreValue < 0) {
        throw std::invalid_argument("Restore value cannot be negative");
    }
    if (!is_alive) return;
    currentEnergy = std::min(maxEnergy, currentEnergy + restoreValue);
}

void Robot::restoreSpeed() {
    currentSpeed = maxSpeed;
}

bool Robot::spendSpeed(int cost) {
    if (cost < 0) {
        throw std::invalid_argument("Const cannot be negative");
    }
    if (cost > currentSpeed) {
        return false;
    } else {
        currentSpeed -= cost;
        return true;
    }
}

bool Robot::isEnemyOf(const Robot& other) const {
    if (faction == Faction::Player || faction == Faction::Teammate) {
        return other.getFaction() == Faction::Enemy;
    } else {
        return other.getFaction() == Faction::Player ||
               other.getFaction() == Faction::Teammate;
    }
}

bool Robot::isTeammateOf(const Robot& other) const {
    if (faction == Faction::Player || faction == Faction::Teammate) {
        return other.getFaction() == Faction::Player ||
               other.getFaction() == Faction::Teammate;
    } else {
        return other.getFaction() == Faction::Enemy;
    }
}

void Robot::interactWith(Robot& other) {
    if (isTeammateOf(other)) {
        other.heal(getAttackPower());
    } else if (isEnemyOf(other)) {
        other.takeDamage(getAttackPower());
        other.removeExpiredStatuses();
        if (!other.isAlive()) {
            gainXP(other.getRewardXP());
        }
    }
}

void Robot::setController(std::unique_ptr<Controller> newController) {
    controller = std::move(newController);
}

const Controller* Robot::getController() const {
    return controller.get();
}

Command Robot::makeTurn(const Field& field, InputHandler& input) {
    if (!controller) {
        throw std::runtime_error("Robot has not controller");
    }
    if (!is_alive) {
        return Command{Action::Wait, Direction::Stop};
    }
    return controller->getCommand(*this, field, input);
}

void Robot::addAbility(Abilities ability) {
    if (ability == Abilities::Heal) {
        abilities.insert({ability, std::make_unique<Heal>()});
    } else if (ability == Abilities::AOE_Hit) {
        abilities.insert({ability, std::make_unique<AOE_Hit>()});
    } else if (ability == Abilities::LongHit) {
        abilities.insert({ability, std::make_unique<LongHit>()});
    } else if (ability == Abilities::Teleportation) {
        abilities.insert({ability, std::make_unique<Teleportation>()});
    }
}

void Robot::useAbility(Abilities ability) {
    if (ability == Abilities::None) return;
    if (!abilities.contains(ability)) return;

    auto usingAbility = abilities.find(ability);
    usingAbility->second->useAbility(*this);
}

void Robot::useAbility(Abilities ability, Field& field) {
    if (ability == Abilities::None) return;
    if (!abilities.contains(ability)) return;

    auto usingAbility = abilities.find(ability);
    usingAbility->second->useAbility(*this, field);
}

void Robot::useAbility(Abilities ability, Field& field, const Point& target) {
    if (ability == Abilities::None) return;
    if (!abilities.contains(ability)) return;

    auto usingAbility = abilities.find(ability);
    usingAbility->second->useAbility(*this, field, target);
}

std::vector<Abilities> Robot::getAbilities() const {
    std::vector<Abilities> result;

    for (const auto& [abil, ptr] : abilities) {
        result.push_back(abil);
    }
    return result;
}

bool Robot::hasAbilityChoise() const {
    return abilityChoise;
}

bool Robot::learnOrUpgradeAbility(Abilities ability) {
    auto abilPtr = getAbility(ability);
    if (!abilPtr) {
        addAbility(ability);
        abilityChoise = false;
        return true;
    }

    if (abilPtr->levelUp()) {
        abilityChoise = false;
        return true;
    }

    return false;
}

IAbility* Robot::getAbility(Abilities ability) const {
    auto iter = abilities.find(ability);
    if (iter != abilities.end()) {
        return iter->second.get();
    } else {
        return nullptr;
    }
}

void Robot::addStatus(std::unique_ptr<IStatus> newStatus) {
    if (!newStatus) return;

    for (auto& s : statuses) {
        if (s->getStatusType() == newStatus->getStatusType()) {
            s->merge(*newStatus);
            return;
        }
    }
    statuses.push_back(std::move(newStatus));
}

bool Robot::canMove() const {
    for (const auto& s : statuses) {
        if (!s->canMove()) return false;
    }
    return true;
}

bool Robot::canUseAbility() const {
    for (const auto& s: statuses) {
        if (!s->canUseAbility()) return false;
    }
    return true;
}

void Robot::tickStatusesStart() {
    for (auto& s : statuses) {
        if (!this->isAlive()) break;
        s->onTurnStart(*this);
    }
    removeExpiredStatuses();
}

void Robot::tickStatusesEnd() {
    for (auto& s : statuses) s->onTurnEnd(*this);
}

void Robot::removeExpiredStatuses() {
    std::erase_if(statuses, [](const auto& s) { 
        return s->isExpired();
    });
}

void Robot::onAbilityAttempt() {
    for (auto& s : statuses) s->onAbilityAttempt(*this);
    removeExpiredStatuses();
}

int Robot::applyStatusesToDamage(int damage) {
    for (auto& s : statuses) {
        damage = s->modifyIncomingDamage(damage);
        if (damage <= 0) break;
    }
    return damage;
}

const std::vector<std::unique_ptr<IStatus>>& Robot::getStatuses() const {
    return statuses;
}

void Robot::addItem(std::unique_ptr<IItem> item) {
    if (!item) return;
    inventory.push_back(std::move(item));
}

const std::vector<std::unique_ptr<IItem>>& Robot::getInventory() const {
    return inventory;
}

std::unique_ptr<IItem> Robot::takeItem(ItemType type) {
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        if ((*it)->getType() == type) {
            auto item = std::move(*it);
            inventory.erase(it);
            return item;
        }
    }
    return nullptr;
}