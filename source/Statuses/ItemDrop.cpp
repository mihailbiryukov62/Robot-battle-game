#include "Statuses/ItemDrop.hpp"
#include "core/Robot.hpp"

ItemDrop::ItemDrop(std::unique_ptr<IItem> item) : pendingItem(std::move(item)), consumed(false) {}

StatusType ItemDrop::getStatusType() const { return StatusType::ItemDrop; }

std::string ItemDrop::getName() const { return "Подобран предмет!"; }

std::string ItemDrop::getDescription() const { return "Появится в инвентаре"; }

void ItemDrop::merge(const IStatus&) {}

void ItemDrop::onTurnStart(Robot& target) {
    if (consumed || !target.isAlive()) return;
    if (pendingItem) target.addItem(std::move(pendingItem));
    consumed = true;
}

bool ItemDrop::isExpired() const { return consumed; }