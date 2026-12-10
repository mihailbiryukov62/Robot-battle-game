#pragma once

#include "Field/Field.hpp"
#include "Game/DifficultyConfig.hpp"
#include <string>
#include <vector>
#include <fstream>

class FixedLevelGenerator {
private:
    std::vector<std::string> levelFiles;

    void readTerrain(std::istream& file, Field& field) const;
    void readFactories(std::istream& file, Field& field, const DifficultyConfig& difficultyConfig) const;
    void readRobots(std::istream& file, Field& field, const DifficultyConfig& difficultyConfig) const;
    void readStatuses(std::istream& file, Field& field) const;

    int readCount(std::istream& file, const Field& field) const;

public:
    explicit FixedLevelGenerator(const std::string& filename);
    explicit FixedLevelGenerator(std::vector<std::string> files);

    bool hasLevel(size_t level) const;
    Field generateLevel(size_t level, const DifficultyConfig& difficultyConfig = DifficultyConfig{}) const;
    const std::vector<std::string>& getLevelFiles() const;
};