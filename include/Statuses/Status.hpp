#pragma once
#include <string>
#include "StatusType.hpp"
#include "StatusState.hpp"

class Robot;

class IStatus {
public:
    virtual ~IStatus() = default;

    virtual StatusType getStatusType() const = 0;
    virtual std::string getName() const = 0;
    virtual std::string getDescription() const = 0;

    virtual void merge(const IStatus& other) = 0;
    virtual bool canMove() const { return true; }
    virtual bool canUseAbility() const { return true; }
    virtual int modifyIncomingDamage(int damage) { return damage; }
    virtual int modifyAttackPower(int base) const { return base; }

    virtual bool isExpired() const = 0;
    
    virtual StatusState getState() const = 0;
};