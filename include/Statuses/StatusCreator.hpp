#pragma once
#include "Status.hpp"
#include <memory>

class StatusCreator {
public:
    std::unique_ptr<IStatus> createStatus(StatusType type) const;
};