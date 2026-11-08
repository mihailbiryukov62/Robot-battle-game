#pragma once
#include "Status.hpp"
#include <memory>

std::unique_ptr<IStatus> createDefaultStatus(StatusType type);
std::string statusName(StatusType type);