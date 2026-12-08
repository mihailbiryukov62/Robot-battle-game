#include "core/KeyBindings.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <set>

namespace {
    const std::map<KeyAction, char> DEFAULT_BINDINGS = {
        {KeyAction::MoveUp, 'w'},
        {KeyAction::MoveDown, 's'},
        {KeyAction::MoveLeft, 'a'},
        {KeyAction::MoveRight, 'd'},
        {KeyAction::Wait, ' '},

        {KeyAction::AbilityAOE, '1'},
        {KeyAction::AbilityLongHit, '2'},
        {KeyAction::AbilityHeal, '3'},
        {KeyAction::AbilityTeleportation, '4'},

        {KeyAction::ItemHealth, '5'},
        {KeyAction::ItemEnergy, '6'},
        {KeyAction::ItemAttackBoost, '7'},

        {KeyAction::ConfirmTarget, '\n'},
        {KeyAction::CycleRenderMode, 'r'},

        {KeyAction::Save, 'f'},
        {KeyAction::Load, 'l'},
        {KeyAction::Exit, 'q'}
    };

    const std::map<std::string, KeyAction> ACTION_NAMES = {
        {"MoveUp", KeyAction::MoveUp},
        {"MoveDown", KeyAction::MoveDown},
        {"MoveLeft", KeyAction::MoveLeft},
        {"MoveRight", KeyAction::MoveRight},

        {"Wait", KeyAction::Wait},

        {"AbilityAOE", KeyAction::AbilityAOE},
        {"AbilityLongHit", KeyAction::AbilityLongHit},
        {"AbilityHeal", KeyAction::AbilityHeal},
        {"AbilityTeleportation", KeyAction::AbilityTeleportation},

        {"ItemHealth", KeyAction::ItemHealth},
        {"ItemEnergy", KeyAction::ItemEnergy},
        {"ItemAttackBoost", KeyAction::ItemAttackBoost},

        {"ConfirmTarget", KeyAction::ConfirmTarget},
        {"CycleRenderMode", KeyAction::CycleRenderMode},

        {"Save", KeyAction::Save},
        {"Load", KeyAction::Load},
        {"Exit", KeyAction::Exit}
    };
};

KeyBindings::KeyBindings() {
    setDefaults();
}

void KeyBindings::setDefaults() {
    bindings = DEFAULT_BINDINGS;
}

char KeyBindings::normalizeKey(char key) const {
    if (key >= 'A' && key <= 'Z') {
        return key - 'A' + 'a';
    }

    return key;
}

bool KeyBindings::parseKey(const std::string& keyName, char& key) const {
    if (keyName == "SPACE") {
        key = ' ';
        return true;
    }

    if (keyName == "ENTER") {
        key = '\n';
        return true;
    }

    if (keyName.size() != 1) {
        return false;
    }

    char symbol = keyName[0];

    if (symbol < 33 || symbol > 126) {
        return false;
    }

    key = normalizeKey(symbol);

    return true;
}

bool KeyBindings::findAction(char key, KeyAction& action) const {
    key = normalizeKey(key);

    for (const auto& bind : bindings) {
        if (bind.second == key) {
            action = bind.first;
            return true;
        }
    }

    return false;
}

bool KeyBindings::loadFromFile(const std::string& filename) {
    setDefaults();
    loadError = true;

    std::ifstream file(filename);

    if (!file.is_open()) return false;

    const std::map<std::string, KeyAction> actionNames = ACTION_NAMES;

    std::map<KeyAction, char> candidate;
    std::set<char> usedKeys;
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream stream(line);

        std::string actionName, keyName, extra;

        if (!(stream >> actionName)) continue;
        if (!(stream >> keyName)) return false;
        if (stream >> extra) return false;

        auto actionIterator = actionNames.find(actionName);
        if (actionIterator == actionNames.end()) return false;

        KeyAction action = actionIterator->second;
        char key;

        if (!parseKey(keyName, key)) return false;
        if (candidate.contains(action)) return false;
        if (usedKeys.contains(key)) return false;

        candidate[action] = key;
        usedKeys.insert(key);
    }

    if (file.bad() || !file.eof()) return false;

    for (const auto& bind : bindings) {
        if (!candidate.contains(bind.first)) return false;
    }

    bindings = std::move(candidate);
    loadError = false;

    return true;
}

char KeyBindings::getKey(KeyAction action) const {
    return bindings.at(action);
}

std::string KeyBindings::getKeyLabel(KeyAction action) const {
    char key = getKey(action);

    if (key == ' ') return "Space";
    if (key == '\n') return "Enter";
    if (key >= 'a' && key <= 'z') key = key - 'a' + 'A';

    return std::string(1, key);
}

bool KeyBindings::hasLoadError() const {
    return loadError;
}