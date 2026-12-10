#include "Levels/FixedLevelGenerator.hpp"
#include "Field/Spawner.hpp"
#include <stdexcept>
#include <utility>

FixedLevelGenerator::FixedLevelGenerator(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open levels file");
    }

    std::string path;

    while (file >> path) {
        levelFiles.push_back(path);
    }

    if (file.bad() || !file.eof() || levelFiles.empty()) {
        throw std::runtime_error("Invalid levels file");
    }
}

FixedLevelGenerator::FixedLevelGenerator(std::vector<std::string> files) : levelFiles(std::move(files)) {
    if (levelFiles.empty()) {
        throw std::invalid_argument("Empty levels list");
    }

    for (const auto& path : levelFiles) {
        if (path.empty()) {
            throw std::invalid_argument("Empty level path");
        }
    }
}

bool FixedLevelGenerator::hasLevel(size_t level) const {
    return level > 0 && level <= levelFiles.size();
}

int FixedLevelGenerator::readCount(std::istream& file, const Field& field) const {
    int count;

    if (!(file >> count) || count < 0 || count > static_cast<int>(field.getWidth() * field.getHeight())) {
        throw std::runtime_error("Invalid objects count");
    }

    return count;
}

void FixedLevelGenerator::readTerrain(std::istream& file, Field& field) const {
    for (size_t y = 0; y < field.getHeight(); y++) {
        std::string row;

        if (!(file >> row) || row.size() != field.getWidth()) {
            throw std::runtime_error("Invalid terrain row");
        }

        for (size_t x = 0; x < field.getWidth(); x++) {
            Point point{static_cast<int>(x), static_cast<int>(y)};

            char symbol = row[x];

            if (symbol == '#') {
                field.setCellTerrain(point, false, 1);
            } else if (symbol >= '1' && symbol <= '3') {
                field.setCellTerrain(point, true, symbol - '0');
            } else {
                throw std::runtime_error("Unknown terrain symbol");
            }
        }
    }
}

void FixedLevelGenerator::readFactories(std::istream& file, Field& field, const DifficultyConfig& difficultyConfig) const {
    int count = readCount(file, field);

    Spawner spawner;

    for (int i = 0; i < count; i++) {
        Point position;
        FactoryConfig config;
        int rank;

        if (!(file >> position.x >> position.y >> config.maxHP >>
              config.cooldown >> config.spawnsPerUpgrade >> rank)) {
            throw std::runtime_error("Invalid factory description");
        }

        if (rank < 0 || rank > static_cast<int>(Rank::Overlord)) {
            throw std::runtime_error("Invalid factory rank");
        }

        config.initialRank = difficultyConfig.getEnemyRank(static_cast<Rank>(rank));
        config.validate();
        spawner.spawnFactory(field, config, position);
    }
}

void FixedLevelGenerator::readRobots(std::istream& file, Field& field, const DifficultyConfig& difficultyConfig) const {
    int count = readCount(file, field);
    Spawner spawner;

    for (int i = 0; i < count; i++) {
        char symbol;
        Point position;
        int rank;
        Faction faction;

        if (!(file >> symbol >> position.x >> position.y >> rank)) {
            throw std::runtime_error("Invalid robot description");
        }

        switch (symbol) {
            case 'P':
                faction = Faction::Player;
                break;

            case 'E':
                faction = Faction::Enemy;
                break;

            case 'T':
                faction = Faction::Teammate;
                break;

            default:
                throw std::runtime_error("Unknown robot faction");
        }

        if (rank < 0 || rank > static_cast<int>(Rank::Overlord)) {
            throw std::runtime_error("Invalid robot rank");
        }

        Rank initRank = static_cast<Rank>(rank);

        if (faction == Faction::Enemy) {
            initRank = difficultyConfig.getEnemyRank(initRank);
        }

        spawner.spawnRobot(field, faction, initRank, position);
    }

    if (!field.getPlayer()) {
        throw std::runtime_error("Level does not contain a player");
    }
}

void FixedLevelGenerator::readStatuses(std::istream& file, Field& field) const {
    int count = readCount(file, field);

    for (int i = 0; i < count; i++) {
        Point position;
        int statusCount;

        if (!(file >> position.x >> position.y >> statusCount)) {
            throw std::runtime_error("Invalid status cell");
        }

        if (statusCount < 1 || statusCount > 2) {
            throw std::runtime_error("Invalid status count");
        }

        if (field.getCell(position).hasStatuses()) {
            throw std::runtime_error("Duplicate status cell");
        }

        for (int j = 0; j < statusCount; j++) {
            int type;

            if (!(file >> type) ||
                type < static_cast<int>(StatusType::Slowdown) ||
                type > static_cast<int>(StatusType::ItemDrop)) {
                throw std::runtime_error("Invalid status type");
            }

            field.addCellStatus(position, static_cast<StatusType>(type));
        }
    }
}

Field FixedLevelGenerator::generateLevel(size_t level, const DifficultyConfig& difficultyConfig) const {
    if (!hasLevel(level)) {
        throw std::out_of_range("Invalid level number");
    }

    std::ifstream file(levelFiles[level - 1]);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open level file");
    }

    int width, height;

    if (!(file >> width >> height) || width <= 0 || height <= 0) {
        throw std::runtime_error("Invalid field size");
    }

    Field field(width, height);

    readTerrain(file, field);
    readFactories(file, field, difficultyConfig);
    readRobots(file, field, difficultyConfig);
    readStatuses(file, field);

    std::string extra;

    if (file >> extra) {
        throw std::runtime_error("Unexpected data in level file");
    }

    if (file.bad() || !file.eof()) {
        throw std::runtime_error("Failed to read level file");
    }

    if (!field.isLayoutValid()) {
        throw std::runtime_error("Invalid level layout");
    }

    return field;
}

const std::vector<std::string>& FixedLevelGenerator::getLevelFiles() const {
    return levelFiles;
}