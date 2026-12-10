#pragma once
#include "Statuses/Status.hpp"

class Burning : public IStatus {
private:
    const int damage;
    int turns;
public:
    Burning(int turns);

    StatusType getStatusType() const;
    std::string getName() const;
    std::string getDescription() const;

    void merge(const IStatus& other);
    void onTurnStart(Robot& target);
    bool isExpired() const;

    StatusState getState() const override;
};