#pragma once

#include "core/Field.hpp"
#include "core/Spawner.hpp"

class RandomFieldGenerator {
private:
    LevelConfig createConfig(size_t level) const;
    size_t getStatusCount(size_t level) const;

public:
    Field generateLevel(size_t level) const;
};