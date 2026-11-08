#pragma once
#include "Status.hpp"
#include <memory>
#include <string>

std::unique_ptr<IStatus> createDefaultStatus(StatusType type);
std::string statusName(StatusType type);