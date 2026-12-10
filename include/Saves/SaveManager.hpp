#pragma once

#include "Saves/SaveState.hpp"
#include <string>
#include <iosfwd>
#include <random>

namespace {
    constexpr int MAX_VALUE = 1000000;
    constexpr int MAX_COUNTER = 1000000000;
    constexpr int MAX_ITEMS = 10000;
    constexpr int MAX_LEVELS = 1000;
}

class SaveManager {
private:
    long long readNumber(std::istream& in, long long min, long long max) const;
    int readInt(std::istream& in, int min = 0, int max = MAX_VALUE) const;
    bool readBool(std::istream& in) const;
    size_t readLevel(std::istream& in) const;

    template<class T>
    T readEnum(std::istream& in, T min, T max) const;

    std::string readString(std::istream& in) const;
    Point readPoint(std::istream& in) const;

    void writeItem(std::ostream& out, const ItemState& item) const;
    ItemState readItem(std::istream& in) const;

    void writeStatus(std::ostream& out, const StatusState& status) const;
    StatusState readStatus(std::istream& in) const;

    void writeRobot(std::ostream& out, const RobotState& robot) const;
    RobotState readRobot(std::istream& in) const;

    void writeFactory(std::ostream& out, const FactoryState& factory) const;
    FactoryState readFactory(std::istream& in) const;

    void writeCell(std::ostream& out, const CellState& cell) const;
    CellState readCell(std::istream& in) const;

    void writeField(std::ostream& out, const FieldState& field) const;
    FieldState readField(std::istream& in) const;

    std::mt19937 readRandomState(std::istream& in) const;

    void writeState(std::ostream& out, const SaveState& state) const;
    SaveState readState(std::istream& in) const;

    void writeDifficulty(std::ostream& out, const DifficultyConfig& config) const;
    DifficultyConfig readDifficulty(std::istream& in) const;

public:
    void save(const SaveState& state, const std::string& filename) const;
    SaveState load(const std::string& filename) const;
};