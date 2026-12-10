#pragma once
#include "Statuses/Status.hpp"

class AttackBuff : public IStatus {
private:
    int bonus;
    int turns;
public:
    AttackBuff(int bonus, int turns);

    StatusType getStatusType() const;
    std::string getName() const;
    std::string getDescription() const;

    int modifyAttackPower(int base) const;
    void merge(const IStatus& other);
    void onTurnEnd(Robot&);
    bool isExpired() const;

    StatusState getState() const override;
};