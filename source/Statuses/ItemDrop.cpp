#include "Statuses/ItemDrop.hpp"
#include "Robots/Robot.hpp"

ItemDrop::ItemDrop(std::unique_ptr<IItem> item, bool consumed) : pendingItem(std::move(item)), consumed(consumed) {
    if ((!consumed && !pendingItem) || (consumed && pendingItem)) {
        throw std::invalid_argument("Invalid ItemDrop state");
    }
}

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

StatusState ItemDrop::getState() const {
    StatusState state{getStatusType(), consumed ? 1 : 0};
    if (pendingItem) state.item = pendingItem->getState();
    return state;
}