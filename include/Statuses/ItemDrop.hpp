#pragma once
#include "Statuses/Status.hpp"
#include "Items/Item.hpp"
#include <memory>

class ItemDrop : public IStatus {
private:
    std::unique_ptr<IItem> pendingItem;
    bool consumed;
public:
    ItemDrop(std::unique_ptr<IItem> item, bool consumed = false);

    StatusType getStatusType() const;
    std::string getName() const;
    std::string getDescription() const;

    void merge(const IStatus&);
    void onTurnStart(Robot& target);
    bool isExpired() const;

    StatusState getState() const override;
};