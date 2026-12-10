#pragma once
#include "Statuses/Status.hpp"

class Shield : public IStatus {
private:
    int absorb;
public:
    Shield(int absorb);

    StatusType getStatusType() const;
    std::string getName() const;
    std::string getDescription() const;

    void merge(const IStatus& other);
    int modifyIncomingDamage(int damage);
    bool isExpired() const;

    StatusState getState() const override;
};