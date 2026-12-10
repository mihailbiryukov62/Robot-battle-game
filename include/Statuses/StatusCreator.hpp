#pragma once
#include "Statuses/Status.hpp"
#include <memory>

class StatusCreator {
public:
    std::unique_ptr<IStatus> createStatus(StatusType type) const;
    std::unique_ptr<IStatus> restoreStatus(const StatusState& state) const;
};