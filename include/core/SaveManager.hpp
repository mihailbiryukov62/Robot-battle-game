#pragma once

#include "SaveState.hpp"
#include <string>

class SaveManager {
public:
    void save(const SaveState& state, const std::string& filename) const;
    SaveState load(const std::string& filename) const;
};