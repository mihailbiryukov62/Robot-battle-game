#pragma once
#include "Status.hpp"

class Overload : public IStatus {
private:
    bool active;
public:
    Overload();

    StatusType getStatusType() const;
    std::string getName() const;
    std::string getDescription() const;

    void merge(const IStatus& other);
    bool canUseAbility() const;
    void onAbilityAttempt(Robot& target);
    bool isExpired() const;
};