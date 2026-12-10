#pragma once
#include "Statuses/Status.hpp"

class Overload : public IStatus {
private:
    bool active;
public:
    explicit Overload(bool active = true);

    StatusType getStatusType() const;
    std::string getName() const;
    std::string getDescription() const;

    void merge(const IStatus& other);
    bool canUseAbility() const;
    void onAbilityAttempt(Robot& target);
    bool isExpired() const;

    StatusState getState() const override;
};