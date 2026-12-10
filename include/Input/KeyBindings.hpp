#pragma once

#include "Input/KeyAction.hpp"
#include <map>
#include <string>

class KeyBindings {
private:
    std::map<KeyAction, char> bindings;
    bool loadError = false;

    void setDefaults();
    char normalizeKey(char key) const;
    bool parseKey(const std::string& keyName, char& key) const;

public:
    KeyBindings();

    bool loadFromFile(const std::string& filename);
    bool findAction(char key, KeyAction& action) const;

    char getKey(KeyAction action) const;
    std::string getKeyLabel(KeyAction action) const;

    bool hasLoadError() const;
};