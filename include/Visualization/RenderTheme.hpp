#pragma once

#include "Visualization/RenderMode.hpp"
#include "Visualization/RenderObject.hpp"

#include <string>
#include <map>

struct RenderStyle {
    std::string symbol;
    std::string color;
};

class RenderTheme {
private:
    std::map<RenderMode, std::map<RenderObject, RenderStyle>> styles;
    bool loadError = false;
    void setDefaults();

public:
    RenderTheme();
    const RenderStyle& getStyle(RenderMode mode, RenderObject object) const;
    bool loadFromFile(const std::string& filename);
    bool hasLoadError() const;
};