#pragma once
#include "Robots/RankConfig.hpp"
#include "Robots/Faction.hpp"
#include "core/Command.hpp"
#include "Controllers/Controller.hpp"
#include "core/Point.hpp"
#include <vector>
#include <memory>
#include <map>
#include "Abilities/Ability.hpp"
#include "Statuses/Status.hpp"
#include "Items/Item.hpp"
#include "Robots/RobotState.hpp"

class Field;

class Robot {
private:
    Faction faction;
    Rank rank;

    Point currentPosition;

    int currentHP, maxHP;
    int attackPower;
    int currentEnergy, maxEnergy;
    int currentXP, requiredXP, rewardXP;
    int maxSpeed, currentSpeed;

    std::unique_ptr<Controller> controller;

    std::map<Abilities, std::unique_ptr<IAbility>> abilities;
    int pendingAbilityChoices;

    std::vector<std::unique_ptr<IStatus>> statuses;
    std::vector<std::unique_ptr<IItem>> inventory;

    void rankUp();
    void restoreAbility(const AbilityState& state);

public:
    Robot(Faction faction, Point position, Rank initRank = Rank::Scrapper);
    explicit Robot(const RobotState& state);
    Faction getFaction() const;
    bool isEnemyOf(const Robot& other) const;
    bool isTeammateOf(const Robot& other) const;
    Rank getRank() const;
    void gainXP(int bonus);

    const Point& getPosition() const;

    int getCurrentHP() const;
    int getMaxHP() const;

    int getAttackPower() const;

    int getCurrentEnergy() const;
    int getMaxEnergy() const;

    int getCurrentXP() const;
    int getRequiredXP() const;
    int getRewardXP() const;

    int getCurrentSpeed() const;
    int getMaxSpeed() const;

    bool isAlive() const;

    void setPosition(const Point& newPosition);

    void takeDamage(int damage);
    void heal(int heal);

    bool spendEnergy(int cost);
    void restoreEnergy(int restoreValue);

    bool spendSpeed(int cost);
    void restoreSpeed();

    void interactWith(Robot& otherRobot);
    void setController(std::unique_ptr<Controller> newController);
    const Controller* getController() const;
    Command makeTurn(const Field& field);

    void addAbility(Abilities ability);
    bool useAbility(Abilities ability, Field& field, const Point& target);
    std::vector<Abilities> getAbilities() const;

    bool hasAbilityChoise() const;
    void clearAbilityChoises();

    IAbility* getAbility(Abilities ability) const;
    bool learnOrUpgradeAbility(Abilities ability);

    void addStatus(std::unique_ptr<IStatus> newStatus);
    bool canMove() const;
    bool canUseAbility() const;

    void tickStatusesStart();
    void tickStatusesEnd();
    void removeExpiredStatuses();

    const std::vector<std::unique_ptr<IStatus>>& getStatuses() const;
    void onAbilityAttempt();
    int applyStatusesToDamage(int damage);

    void addItem(std::unique_ptr<IItem> item);
    const std::vector<std::unique_ptr<IItem>>& getInventory() const;
    std::unique_ptr<IItem> takeItem(ItemType type);

    void prepareForNextLevel(bool keepStatuses = false);
    RobotState getState() const;
};