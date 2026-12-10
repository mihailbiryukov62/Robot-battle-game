#include "Visualization/RenderTheme.hpp"

#include <fstream>
#include <sstream>
#include <set>
#include <utility>

namespace {
    const std::map<RenderObject, RenderStyle> DEFAULT_STYLES = {
        {RenderObject::Player, {"@", "\033[36m"}},
        {RenderObject::Enemy, {"E", "\033[31m"}},
        {RenderObject::Teammate, {"T", "\033[32m"}},
        {RenderObject::Factory, {"F", "\033[35m"}},

        {RenderObject::Passable, {"COST", "\033[37m"}},
        {RenderObject::Impassable, {"#", "\033[33m"}},

        {RenderObject::StatusCell, {"COST", "\033[38;2;244;164;96m"}},
        {RenderObject::StatusesCell, {"COST", "\033[38;2;255;102;0m"}},

        {RenderObject::Cursor, {"X", "\033[90m"}},
        {RenderObject::Fog, {" ", "\033[90m"}},

        {RenderObject::ExploredPassable, {".", "\033[2m\033[90m"}},
        {RenderObject::ExploredImpassable, {"#", "\033[2m\033[90m"}}
    };

    const std::map<std::string, RenderMode> MODE_NAMES = {
        {"Normal", RenderMode::Normal},
        {"HighlightEnemies", RenderMode::HighlightEnemies},
        {"HighlightImpassable", RenderMode::HighlightImpassable},
        {"HighlightStatusCells", RenderMode::HighlightStatusCells}
    };

    const std::map<std::string, RenderObject> OBJECT_NAMES = {
        {"Player", RenderObject::Player},
        {"Enemy", RenderObject::Enemy},
        {"Teammate", RenderObject::Teammate},
        {"Factory", RenderObject::Factory},
        {"Passable", RenderObject::Passable},
        {"Impassable", RenderObject::Impassable},
        {"StatusCell", RenderObject::StatusCell},
        {"StatusesCell", RenderObject::StatusesCell},
        {"Cursor", RenderObject::Cursor},
        {"Fog", RenderObject::Fog},
        {"ExploredPassable", RenderObject::ExploredPassable},
        {"ExploredImpassable", RenderObject::ExploredImpassable}
    };

    const std::map<std::string, std::string> COLORS = {
        {"Black", "\033[30m"},
        {"Red", "\033[31m"},
        {"Green", "\033[32m"},
        {"Yellow", "\033[33m"},
        {"Blue", "\033[34m"},
        {"Magenta", "\033[35m"},
        {"Cyan", "\033[36m"},
        {"White", "\033[37m"},
        {"Gray", "\033[90m"},
        {"DimGray", "\033[2m\033[90m"},

        {"LightOrange", "\033[38;2;244;164;96m"},
        {"Orange", "\033[38;2;255;102;0m"},

        {"HighlightRed", "\033[1;97;41m"},
        {"HighlightYellow", "\033[1;30;103m"},
        {"HighlightMagenta", "\033[1;97;105m"}
    };
}

RenderTheme::RenderTheme() {
    setDefaults();
}

void RenderTheme::setDefaults() {
    styles.clear();

    for (RenderMode mode : {RenderMode::Normal, RenderMode::HighlightEnemies,
         RenderMode::HighlightImpassable, RenderMode::HighlightStatusCells}) {
        styles[mode] = DEFAULT_STYLES;
    }
    styles[RenderMode::HighlightEnemies][RenderObject::Enemy].color = COLORS.at("HighlightRed");
    styles[RenderMode::HighlightImpassable][RenderObject::Impassable].color = COLORS.at("HighlightYellow");
    styles[RenderMode::HighlightStatusCells][RenderObject::StatusCell].color = COLORS.at("HighlightMagenta");
    styles[RenderMode::HighlightStatusCells][RenderObject::StatusesCell].color = COLORS.at("HighlightMagenta");
}

const RenderStyle& RenderTheme::getStyle(RenderMode mode, RenderObject object) const {
    return styles.at(mode).at(object);
}

bool RenderTheme::hasLoadError() const { return loadError; }

bool RenderTheme::loadFromFile(const std::string& filename) {
    setDefaults();
    loadError = true;

    std::ifstream file(filename);
    if (!file.is_open()) return false;

    RenderTheme candidate;
    std::set<std::pair<RenderMode, RenderObject>> used;
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream row(line);
        std::string modeName, objectName, symbol, colorName;
        std::string extra;

        if (!(row >> modeName)) continue;
        if (!(row >> objectName >> symbol >> colorName) || row >> extra) return false;

        auto mode = MODE_NAMES.find(modeName);
        auto object = OBJECT_NAMES.find(objectName);
        auto color = COLORS.find(colorName);

        if (mode == MODE_NAMES.end() || object == OBJECT_NAMES.end() || color == COLORS.end()) return false;

        if (symbol == "SPACE") {
            if (object->second != RenderObject::Fog) return false;
            symbol = " ";
        } else if (symbol == "COST") {
            if (object->second != RenderObject::Passable &&
                object->second != RenderObject::StatusCell &&
                object->second != RenderObject::StatusesCell) {
                return false;
            }
        } else if (symbol.size() != 1 ||
            symbol[0] < 33 || symbol[0] > 126) {
            return false;
        }

        auto key = std::make_pair(mode->second, object->second);
        if (!used.insert(key).second) return false;
        candidate.styles[mode->second][object->second] = RenderStyle{symbol, color->second};
    }

    if (file.bad() || !file.eof() || used.empty()) return false;
    styles = std::move(candidate.styles);
    loadError = false;

    return true;
}