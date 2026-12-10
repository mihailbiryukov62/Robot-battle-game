#include "Robots/Robot.hpp"
#include "Abilities/Heal.hpp"
#include "Abilities/AOE_Hit.hpp"
#include "Abilities/LongHit.hpp"
#include "Abilities/Teleportation.hpp"
#include "Controllers/RandomController.hpp"
#include "Statuses/StatusCreator.hpp"
#include "Items/ItemCreator.hpp"
#include <set>
#include <utility>
#include <vector>
#include <stdexcept>
#include <string>
#include <algorithm>

namespace {
    constexpr int INTERACT_ENERGY_COST = 3;
    constexpr int MOVE_ENERGY_COST = 1;
}

Robot::Robot(Faction faction, Point position, Rank initRank) {
    if (faction != Faction::Player && faction != Faction::Teammate &&
        faction != Faction::Enemy) {
        throw std::invalid_argument("Invalid faction");
    }

    if (initRank < Rank::Scrapper || initRank > Rank::Overlord) {
        throw std::invalid_argument("Invalid initial rank");
    }

    this->faction = faction;
    rank = initRank;
    currentPosition = position;

    const RankData& initRankData = RANK_TABLE[static_cast<size_t>(rank)];

    maxHP = currentHP = initRankData.maxHP;
    attackPower = initRankData.attackPower;
    maxEnergy = currentEnergy = initRankData.maxEnergy;
    currentXP = 0;
    requiredXP = initRankData.requiredXP;
    rewardXP = initRankData.rewardXP;
    maxSpeed = currentSpeed = initRankData.speed;

    pendingAbilityChoices = 1;
}

Robot::Robot(const RobotState& state) : Robot(state.faction, state.position, state.rank) {
    if (state.currentHP <= 0 || state.currentHP > maxHP ||
        state.currentEnergy < 0 || state.currentEnergy > maxEnergy ||
        state.currentSpeed < 0 || state.currentSpeed > maxSpeed ||
        state.currentXP < 0) {
        throw std::invalid_argument("Invalid robot characteristics");
    }

    if (state.pendingAbilityChoices < 0 ||
        state.pendingAbilityChoices > static_cast<int>(rank) + 1) {
        throw std::invalid_argument("Invalid ability choices count");
    }

    if (faction != Faction::Player && !state.inventory.empty()) {
        throw std::invalid_argument("Computer robot cannot have inventory");
    }

    currentHP = state.currentHP;
    currentEnergy = state.currentEnergy;
    currentXP = state.currentXP;
    currentSpeed = state.currentSpeed;
    pendingAbilityChoices = state.pendingAbilityChoices;

    for (const AbilityState& ability : state.abilities) {
        restoreAbility(ability);
    }

    StatusCreator statusCreator;
    std::set<StatusType> restoredTypes;

    for (const StatusState& status : state.statuses) {
        if (!restoredTypes.insert(status.type).second) {
            throw std::invalid_argument("Duplicate robot status");
        }

        if (faction != Faction::Player && status.type == StatusType::ItemDrop) {
            throw std::invalid_argument("Invalid ItemDrop owner");
        }

        statuses.push_back(statusCreator.restoreStatus(status));
    }

    ItemCreator itemCreator;

    for (const ItemState& item : state.inventory) {
        inventory.push_back(itemCreator.restoreItem(item));
    }

    if (faction != Faction::Player) {
        setController(std::make_unique<RandomController>());
    }
}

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
bool Robot::isAlive() const { return currentHP > 0; }
int Robot::getCurrentSpeed() const { return currentSpeed; }
int Robot::getMaxSpeed() const { return maxSpeed; }

int Robot::getAttackPower() const {
    int result = attackPower;
    for (const auto& s : statuses) {
        if (s->isExpired()) continue;
        result = s->modifyAttackPower(result);
    }
    return result;
}

void Robot::rankUp() {
    if (rank == Rank::Overlord) return;

    currentXP -= requiredXP;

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
    rewardXP = newRankData.rewardXP;

    ++pendingAbilityChoices;
}

void Robot::gainXP(int bonusXP) {
    if (bonusXP < 0) {
        throw std::invalid_argument("Bonus XP cannot be negative");
    }

    currentXP += bonusXP;
    if (rank != Rank::Overlord&& currentXP >= requiredXP) {
        rankUp();
    }
}

void Robot::setPosition(const Point& newPosition) {
    currentPosition = newPosition;
}

void Robot::takeDamage(int damage) {
    if (damage < 0) throw std::invalid_argument("Damage cannot be negative");
    if (!isAlive()) return;

    damage = applyStatusesToDamage(damage);
    if (damage <= 0) return;

    currentHP = std::max(0, currentHP - damage);
}

void Robot::heal(int heal) {
    if (heal < 0) {
        throw std::invalid_argument("Heal cannot be negative");
    }
    if (!isAlive()) {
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
    if (!isAlive()) return;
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
    if (!isAlive() || !other.isAlive()) return;
    if (this == &other) return;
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
    if (!newController) {
        throw std::invalid_argument("Controller cannot be nullptr");
    }
    controller = std::move(newController);
}

const Controller* Robot::getController() const {
    return controller.get();
}

Command Robot::makeTurn(const Field& field) {
    if (!controller) {
        throw std::runtime_error("Robot has not controller");
    }
    if (!isAlive()) {
        return Command{Action::Wait, Direction::Stop};
    }
    return controller->getCommand(*this, field);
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

bool Robot::useAbility(Abilities ability, Field& field, const Point& target) {
    auto* learned = getAbility(ability);

    if (!isAlive() || !learned || !canUseAbility()) return false;

    return learned->useAbility(*this, field, target);
}

std::vector<Abilities> Robot::getAbilities() const {
    std::vector<Abilities> result;

    for (const auto& [abil, ptr] : abilities) {
        result.push_back(abil);
    }
    return result;
}

bool Robot::hasAbilityChoise() const {
    return pendingAbilityChoices > 0;
}

bool Robot::learnOrUpgradeAbility(Abilities ability) {
    if (!hasAbilityChoise() || ability == Abilities::None) return false;
    auto abilPtr = getAbility(ability);
    if (!abilPtr) {
        addAbility(ability);
        --pendingAbilityChoices;
        return true;
    }

    if (abilPtr->levelUp()) {
        --pendingAbilityChoices;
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
        if (s->isExpired()) continue;
        if (!s->canMove()) return false;
    }
    return true;
}

bool Robot::canUseAbility() const {
    for (const auto& s: statuses) {
        if (s->isExpired()) continue;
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
        if (s->isExpired()) continue;
        damage = s->modifyIncomingDamage(damage);
        if (damage <= 0) break;
    }
    return damage;
}

const std::vector<std::unique_ptr<IStatus>>& Robot::getStatuses() const {
    return statuses;
}

void Robot::addItem(std::unique_ptr<IItem> item) {
    if (!item || faction != Faction::Player) return;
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

void Robot::prepareForNextLevel(bool keepStatuses) {
    currentEnergy = maxEnergy;
    restoreSpeed();
    if (!keepStatuses) statuses.clear();
}

RobotState Robot::getState() const {
    RobotState state{};

    state.faction = faction;
    state.rank = rank;
    state.position = currentPosition;

    state.currentHP = currentHP;
    state.currentEnergy = currentEnergy;
    state.currentXP = currentXP;
    state.currentSpeed = currentSpeed;
    state.pendingAbilityChoices = pendingAbilityChoices;

    for (const auto& [type, ability] : abilities) {
        state.abilities.push_back(AbilityState{type, ability->getCurrentLevel()});
    }

    for (const auto& status : statuses) {
        state.statuses.push_back(status->getState());
    }

    for (const auto& item : inventory) {
        state.inventory.push_back(item->getState());
    }

    return state;
}

void Robot::restoreAbility(const AbilityState& state) {
    if (state.level < 1 || state.level > 3) {
        throw std::invalid_argument("Invalid ability level");
    }

    if (getAbility(state.type)) {
        throw std::invalid_argument("Duplicate ability");
    }

    addAbility(state.type);

    IAbility* ability = getAbility(state.type);

    if (!ability) {
        throw std::invalid_argument("Invalid ability type");
    }

    while (ability->getCurrentLevel() < state.level) {
        if (!ability->levelUp()) {
            throw std::logic_error("Failed to restore ability level");
        }
    }
}

void Robot::clearAbilityChoises() {
    pendingAbilityChoices = 0;
}