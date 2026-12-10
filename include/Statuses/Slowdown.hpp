#pragma once
#include "Statuses/Status.hpp"

class Slowdown : public IStatus {
private:
    int turns;
public:
    Slowdown(int turns);

    StatusType getStatusType() const;
    std::string getName() const;
    std::string getDescription() const;

    void merge(const IStatus& other);
    void onTurnEnd(Robot& target);
    bool canMove() const;
    bool isExpired() const;

    StatusState getState() const override;
};