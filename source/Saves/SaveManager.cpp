#include "Saves/SaveManager.hpp"

#include <fstream>
#include <sstream>
#include <iomanip>
#include <filesystem>
#include <stdexcept>
#include <limits>

long long SaveManager::readNumber(std::istream& in, long long min, long long max) const {
    long long value;
    if (!(in >> value) || value < min || value > max) {
        throw std::runtime_error("Invalid number in save file");
    }
    return value;
}

int SaveManager::readInt(std::istream& in, int min, int max) const {
    return static_cast<int>(readNumber(in, min, max));
}

bool SaveManager::readBool(std::istream& in) const {
    return readInt(in, 0, 1) == 1;
}

size_t SaveManager::readLevel(std::istream& in) const {
    in >> std::ws;
    size_t level;

    if (in.peek() == '-' || !(in >> level) || level == 0) {
        throw std::runtime_error("Invalid level number");
    }

    return level;
}

template<class T>
T SaveManager::readEnum(std::istream& in, T min, T max) const {
    return static_cast<T>(readInt(in, static_cast<int>(min), static_cast<int>(max)));
}

std::string SaveManager::readString(std::istream& in) const {
    std::string value;
    in >> std::ws;

    if (in.peek() != '"' || !(in >> std::quoted(value))) {
        throw std::runtime_error("Invalid string in save file");
    }

    if (value.size() > 4096) {
        throw std::runtime_error("String is too long");
    }
    return value;
}

Point SaveManager::readPoint(std::istream& in) const {
    Point point;
    point.x = readInt(in, 0, 49);
    point.y = readInt(in, 0, 49);
    return point;
}

void SaveManager::writeItem(std::ostream& out, const ItemState& item) const {
    out << static_cast<int>(item.type) << ' ' << item.value << ' ' << item.turns << '\n';
}

ItemState SaveManager::readItem(std::istream& in) const {
    ItemState item{};

    item.type = readEnum(in, ItemType::HealthPotion, ItemType::AttackBoost);
    item.value = readInt(in, 1);
    item.turns = readInt(in);

    return item;
}

void SaveManager::writeStatus(std::ostream& out, const StatusState& status) const {
    out << static_cast<int>(status.type) << ' ' << status.value << ' '
        << status.turns << ' ' << status.item.has_value() << '\n';

    if (status.item) {
        writeItem(out, *status.item);
    }
}

StatusState SaveManager::readStatus(std::istream& in) const {
    StatusState status{};

    status.type = readEnum(in, StatusType::Slowdown, StatusType::AttackBuff);
    status.value = readInt(in);
    status.turns = readInt(in);

    if (readBool(in)) status.item = readItem(in);
    return status;
}

void SaveManager::writeRobot(std::ostream& out, const RobotState& robot) const {
    out << static_cast<int>(robot.faction) << ' '
        << static_cast<int>(robot.rank) << ' '
        << robot.position.x << ' '
        << robot.position.y << ' '
        << robot.currentHP << ' '
        << robot.currentEnergy << ' '
        << robot.currentXP << ' '
        << robot.currentSpeed << ' '
        << robot.pendingAbilityChoices << '\n';

    out << robot.abilities.size() << '\n';

    for (const auto& ability : robot.abilities) {
        out << static_cast<int>(ability.type) << ' ' << ability.level << '\n';
    }

    out << robot.statuses.size() << '\n';

    for (const auto& status : robot.statuses) {
        writeStatus(out, status);
    }

    out << robot.inventory.size() << '\n';

    for (const auto& item : robot.inventory) {
        writeItem(out, item);
    }
}

RobotState SaveManager::readRobot(std::istream& in) const {
    RobotState robot{};

    robot.faction = readEnum(in, Faction::Player, Faction::Enemy);
    robot.rank = readEnum(in, Rank::Scrapper, Rank::Overlord);
    robot.position = readPoint(in);
    robot.currentHP = readInt(in, 1, 30);
    robot.currentEnergy = readInt(in, 0, 15);
    robot.currentXP = readInt(in, 0, MAX_COUNTER);
    robot.currentSpeed = readInt(in, 0, 6);
    robot.pendingAbilityChoices = readInt(in, 0, 8);

    int abilityCount = readInt(in, 0, 4);

    for (int i = 0; i < abilityCount; i++) {
        AbilityState ability{};

        ability.type = readEnum(in, Abilities::AOE_Hit, Abilities::Teleportation);
        ability.level = readInt(in, 1, 3);

        robot.abilities.push_back(ability);
    }

    int statusCount = readInt(in, 0, 6);

    for (int i = 0; i < statusCount; i++) {
        robot.statuses.push_back(readStatus(in));
    }

    int itemCount = readInt(in, 0, MAX_ITEMS);

    for (int i = 0; i < itemCount; i++) {
        robot.inventory.push_back(readItem(in));
    }

    return robot;
}

void SaveManager::writeFactory(std::ostream& out, const FactoryState& factory) const {
    out << factory.position.x << ' '
        << factory.position.y << ' '
        << factory.currentHP << ' '
        << factory.maxHP << ' '
        << static_cast<int>(factory.spawnRank) << ' '
        << factory.spawnCooldown << ' '
        << factory.spawnCooldownMax << ' '
        << factory.spawnCount << ' '
        << factory.spawnsPerUpgrade << '\n';
}

FactoryState SaveManager::readFactory(std::istream& in) const {
    FactoryState factory{};

    factory.position = readPoint(in);
    factory.currentHP = readInt(in, 1, std::numeric_limits<int>::max());
    factory.maxHP = readInt(in, 1, std::numeric_limits<int>::max());
    factory.spawnRank = readEnum(in, Rank::Scrapper, Rank::Overlord);
    factory.spawnCooldown = readInt(in);
    factory.spawnCooldownMax = readInt(in);
    factory.spawnCount = readInt(in, 0, MAX_COUNTER);
    factory.spawnsPerUpgrade = readInt(in, 1);

    return factory;
}

void SaveManager::writeCell(std::ostream& out, const CellState& cell) const {
    out << cell.passable << ' '
        << cell.movementCost << ' '
        << cell.visible << ' '
        << cell.explored << ' '
        << cell.statuses.size();

    for (StatusType status : cell.statuses) {
        out << ' ' << static_cast<int>(status);
    }

    out << '\n';
}

CellState SaveManager::readCell(std::istream& in) const {
    CellState cell{};

    cell.passable = readBool(in);
    cell.movementCost = readInt(in, 1, 3);
    cell.visible = readBool(in);
    cell.explored = readBool(in);

    int count = readInt(in, 0, 2);

    for (int i = 0; i < count; i++) {
        cell.statuses.push_back(readEnum(in, StatusType::Slowdown, StatusType::ItemDrop));
    }

    return cell;
}

void SaveManager::writeField(std::ostream& out, const FieldState& field) const {
    out << field.width << ' ' << field.height << '\n';

    for (const auto& row : field.cells) {
        for (const auto& cell : row) {
            writeCell(out, cell);
        }
    }

    out << field.robots.size() << '\n';

    for (const auto& robot : field.robots) {
        writeRobot(out, robot);
    }

    out << field.factories.size() << '\n';

    for (const auto& factory : field.factories) {
        writeFactory(out, factory);
    }
}

FieldState SaveManager::readField(std::istream& in) const {
    FieldState field{};
    field.width = readInt(in, 20, 50);
    field.height = readInt(in, 20, 50);
    field.cells.resize(field.height);

    for (size_t y = 0; y < field.height; y++) {
        for (size_t x = 0; x < field.width; x++) {
            field.cells[y].push_back(readCell(in));
        }
    }

    int maxEntities = static_cast<int>(field.width * field.height);
    int robotCount = readInt(in, 1, maxEntities);

    for (int i = 0; i < robotCount; i++) {
        field.robots.push_back(readRobot(in));
    }

    int factoryCount = readInt(in, 0, maxEntities / 4);

    for (int i = 0; i < factoryCount; i++) {
        field.factories.push_back(readFactory(in));
    }

    return field;
}

std::mt19937 SaveManager::readRandomState(std::istream& in) const {
    std::ostringstream data;
    bool nonZero = false;

    for (size_t i = 0; i < std::mt19937::state_size; i++) {
        long long value = readNumber(in, 0, 4294967295LL);
        if (value != 0) nonZero = true;
        data << value << ' ';
    }

    if (!nonZero) {
        throw std::runtime_error("Invalid random generator state");
    }

    data << readInt(in, 0, std::mt19937::state_size);
    std::istringstream stream(data.str());
    std::mt19937 generator;

    if (!(stream >> generator)) {
        throw std::runtime_error("Failed to restore random generator");
    }

    return generator;
}

void SaveManager::writeState(std::ostream& out, const SaveState& state) const {
    out << "Robot Battle Game Save\n";

    out << static_cast<int>(state.mode) << ' ' << state.game.currentLevel << ' '
        << static_cast<int>(state.game.loop.phase) << '\n';

    writeDifficulty(out, state.game.difficultyConfig);
    out << state.game.loop.playerAbilityUsed << '\n';

    out << std::quoted(state.game.loop.lastMessage) << '\n';
    out << state.levelFiles.size() << '\n';

    for (const auto& path : state.levelFiles) {
        out << std::quoted(path) << '\n';
    }

    out << state.game.randomState << '\n';
    writeField(out, state.game.loop.field);
    out << "END\n";
}

SaveState SaveManager::readState(std::istream& in) const {
    std::string header;

    if (!std::getline(in, header) || header != "Robot Battle Game Save") {
        throw std::runtime_error("Invalid save file header");
    }

    SaveState state{};
    state.mode = readEnum(in, GameMode::Fixed, GameMode::Endless);
    state.game.currentLevel = readLevel(in);
    state.game.loop.phase = readEnum(in, TurnPhase::RoundStart, TurnPhase::Finished);

    if (state.game.loop.phase != TurnPhase::AbilitySelection &&
        state.game.loop.phase != TurnPhase::PlayerAction) {
        throw std::runtime_error("Invalid saved game phase");
    }

    state.game.difficultyConfig = readDifficulty(in);
    state.game.loop.playerAbilityUsed = readBool(in);

    state.game.loop.lastMessage = readString(in);
    int pathCount = readInt(in, 0, MAX_LEVELS);

    for (int i = 0; i < pathCount; i++) {
        std::string path = readString(in);

        if (path.empty()) {
            throw std::runtime_error("Empty level path");
        }

        state.levelFiles.push_back(path);
    }

    if (state.mode == GameMode::Fixed) {
        if (state.game.currentLevel > state.levelFiles.size()) {
            throw std::runtime_error("Invalid fixed level number");
        }
    } else if (!state.levelFiles.empty()) {
        throw std::runtime_error("Unexpected fixed level files");
    }

    if (state.mode == GameMode::Random && state.game.currentLevel > 5) {
        throw std::runtime_error("Invalid random level number");
    }

    state.game.randomState = readRandomState(in);
    state.game.loop.field = readField(in);
    std::string end;

    if (!(in >> end) || end != "END") {
        throw std::runtime_error("Invalid end of save file");
    }

    in >> std::ws;

    if (in.bad() || !in.eof()) {
        throw std::runtime_error("Unexpected data after save file");
    }

    return state;
}

void SaveManager::writeDifficulty(std::ostream& out, const DifficultyConfig& config) const {
    out << static_cast<int>(config.getDifficulty()) << ' ' << config.getModifiers().size();

    for (GameModifier modifier : config.getModifiers()) {
        out << ' ' << static_cast<int>(modifier);
    }

    out << '\n';
}

DifficultyConfig SaveManager::readDifficulty(std::istream& in) const {
    Difficulty difficulty = readEnum(in, Difficulty::Easy, Difficulty::Hard);

    int count = readInt(in, 0, 2);
    std::vector<GameModifier> modifiers;

    for (int i = 0; i < count; i++) {
        modifiers.push_back(readEnum(in, GameModifier::SingleAbility, GameModifier::NoAbilityUpgrade));
    }

    return DifficultyConfig(difficulty, modifiers);
}

SaveState SaveManager::load(const std::string& filename) const {
    if (std::filesystem::file_size(filename) > 4 * 1024 * 1024) {
        throw std::runtime_error("Save file is too large");
    }

    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open save file");
    }

    return readState(file);
}

void SaveManager::save(const SaveState& state, const std::string& filename) const {
    std::filesystem::path path(filename);
    if (!path.parent_path().empty()) {
        std::filesystem::create_directories(path.parent_path());
    }

    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to create save file");
    }

    writeState(file, state);
    file.close();

    if (!file) {
        throw std::runtime_error("Failed to write save file");
    }
}